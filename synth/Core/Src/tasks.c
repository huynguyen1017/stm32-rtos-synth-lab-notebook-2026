/*
 * tasks.c — FreeRTOS task bodies (AudioTask, LinkTask, StatsTask), event queue, and T33 demo modes
 *
 * Brief overview:
 *   - AudioTask (osPriorityHigh, 512w): owns all voice/envelope/volume state, drains
 *     the 16-event queue each 1 ms batch, renders 48 samples, and records DWT cycles.
 *   - LinkTask (osPriorityAboveNormal, 256w): posts non-blocking Note/Volume events
 *     into AudioTask's queue (runs T14 chord+volume sequence until T26 UART RX merges).
 *   - StatsTask (osPriorityBelowNormal, 512w): 100 ms stats/LED period, computes
 *     idle-based CPU load (T17), tracks stack high-water marks (T11), and runs the
 *     T33 busy-CPU / priority-inversion stress modes switched by B1 (PC13).
 */
#include "tasks.h"
#include "main.h"
#include "audio_out.h"
#include "events.h"
#include "timing.h"
#include "voices.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

/* Stack high-water marks (words remaining) and dropped-queue-event counter. */
volatile uint32_t    task_stack_hwm_audio          = 0U;
volatile uint32_t    task_stack_hwm_link           = 0U;
volatile uint32_t    task_stack_hwm_stats          = 0U;
volatile uint32_t    task_dropped_events           = 0U;
volatile demo_mode_t task_demo_mode                = DEMO_MODE_NORMAL;
volatile uint8_t     task_long_press_link_test_req = 0U;

/* 16-item single-producer / single-consumer event queue from LinkTask -> AudioTask. */
static QueueHandle_t   audio_event_queue = NULL;
static UBaseType_t     audio_base_prio   = 0U;
static volatile uint32_t b1_press_ms     = 0U;
static volatile uint8_t  b1_is_down      = 0U;
static volatile uint8_t  b1_short_req    = 0U;

/* Return T33 bitmask for the T29 stats packet `flags` byte (bits 1 and 2). */
uint8_t tasks_get_demo_flags(void)
{
    uint8_t flags = 0U;
    demo_mode_t m = task_demo_mode;
    if ((m == DEMO_MODE_BUSY) || (m == DEMO_MODE_BUSY_LOW_AUDIO)) {
        flags |= STATS_FLAG_DEMO_BUSY;
    }
    if (m == DEMO_MODE_BUSY_LOW_AUDIO) {
        flags |= STATS_FLAG_DEMO_LOW_AUDIO;
    }
    return flags;
}

/* EXTI callback for blue button B1 (PC13, active-low on NUCLEO-L476RG):
   Short press (< 2000 ms) cycles T33 demo modes; long press (>= 2000 ms) triggers T31. */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin != B1_Pin) {
        return;
    }

    uint32_t now_ms = HAL_GetTick();
    if (HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin) == GPIO_PIN_RESET) {
        /* Button pressed (falling edge) — ignore bounce within 30 ms. */
        if ((b1_is_down == 0U) && ((now_ms - b1_press_ms) >= 30U)) {
            b1_is_down  = 1U;
            b1_press_ms = now_ms;
        }
    } else {
        /* Button released (rising edge) — classify short vs >= 2 s long press. */
        if (b1_is_down != 0U) {
            uint32_t held_ms = now_ms - b1_press_ms;
            b1_is_down = 0U;
            if (held_ms >= 2000U) {
                task_long_press_link_test_req = 1U;
            } else if (held_ms >= 30U) {
                b1_short_req = 1U;
            }
        }
    }
}

/* Apply T33 priority transition safely from task context using vTaskPrioritySet. */
static void advance_demo_mode_if_requested(void)
{
    if (b1_short_req == 0U) {
        return;
    }
    b1_short_req = 0U;

    demo_mode_t next = (demo_mode_t)(((uint32_t)task_demo_mode + 1U) % 3U);
    task_demo_mode = next;

    if ((AudioTaskHandle != NULL) && (StatsTaskHandle != NULL)) {
        if (next == DEMO_MODE_BUSY_LOW_AUDIO) {
            /* Drop AudioTask below StatsTask so Busy StatsTask starves AudioTask. */
            UBaseType_t stats_prio = uxTaskPriorityGet((TaskHandle_t)StatsTaskHandle);
            UBaseType_t low_prio   = (stats_prio > 1U) ? (stats_prio - 1U) : 1U;
            vTaskPrioritySet((TaskHandle_t)AudioTaskHandle, low_prio);
        } else {
            /* Restore AudioTask's original high priority cleanly without reset. */
            vTaskPrioritySet((TaskHandle_t)AudioTaskHandle, audio_base_prio);
        }
    }
}

/* Create the LinkTask -> AudioTask queue before osKernelStart(). */
void tasks_init_queues(void)
{
    audio_event_queue = xQueueCreate(AUDIO_EVENT_QUEUE_LENGTH, sizeof(synth_event_t));
    configASSERT(audio_event_queue != NULL);
}

/* Enqueue one note/volume/all-off event with zero wait; increment counter if full. */
uint8_t tasks_post_event(uint8_t type, uint8_t value)
{
    synth_event_t ev;
    ev.type = type;
    ev.value = value;

    if (audio_event_queue == NULL) {
        return 0U;
    }

    if (xQueueSend(audio_event_queue, &ev, 0U) != pdPASS) {
        task_dropped_events++;
        return 0U;
    }
    return 1U;
}

/* Drain all queued events at the start of an audio batch (called only by AudioTask). */
static void drain_audio_events(void)
{
    synth_event_t ev;

    if (audio_event_queue == NULL) {
        return;
    }

    while (xQueueReceive(audio_event_queue, &ev, 0U) == pdPASS) {
        switch (ev.type) {
        case PROTOCOL_NOTE_ON:
            voices_note_on(ev.value);
            break;
        case PROTOCOL_NOTE_OFF:
            voices_note_off(ev.value);
            break;
        case PROTOCOL_VOLUME:
            voices_set_volume(ev.value);
            break;
        case EVENT_ALL_OFF:
            voices_all_off();
            break;
        default:
            break;
        }
    }
}

/* AudioTask loop: woken every 1.0002 ms by DMA half/full notification. */
void tasks_audio_entry(void)
{
    audio_base_prio = uxTaskPriorityGet(NULL);
    audio_out_start();

    for (;;) {
        (void)ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        /* T16 flag order: mark busy BEFORE clearing pending to avoid race window. */
        audio_busy = 1U;
        __DMB();
        audio_pending = 0U;

        uint32_t t_start = timing_cycles_now();
        uint32_t half = audio_active_half;
        drain_audio_events();
        voices_render(audio_out_half_ptr(half), AUDIO_BLOCK_SAMPLES);
        uint32_t t_end = timing_cycles_now();

        timing_record_render(t_start, t_end);
        timing_maybe_inject_fault();

        audio_busy = 0U;
    }
}

/* LinkTask loop: feeds test chord/volume events into queue (replaced by UART RX in T26). */
void tasks_link_entry(void)
{
    static const uint8_t test_volumes[] = { 220U, 140U, 80U };
    uint32_t round = 0U;

    for (;;) {
        (void)tasks_post_event(PROTOCOL_VOLUME, test_volumes[round % 3U]);
        round++;

        (void)tasks_post_event(PROTOCOL_NOTE_ON, 0U);  /* C4 */
        osDelay(500);
        (void)tasks_post_event(PROTOCOL_NOTE_ON, 2U);  /* E4 */
        osDelay(500);
        (void)tasks_post_event(PROTOCOL_NOTE_ON, 4U);  /* G4 */
        osDelay(1000);

        (void)tasks_post_event(PROTOCOL_NOTE_OFF, 0U);
        (void)tasks_post_event(PROTOCOL_NOTE_OFF, 2U);
        (void)tasks_post_event(PROTOCOL_NOTE_OFF, 4U);
        osDelay(1000);
    }
}

/* StatsTask loop: 10 Hz stats/LED cadence + T33 9 ms DWT busy-burn stress mode. */
void tasks_stats_entry(void)
{
    for (;;) {
        advance_demo_mode_if_requested();
        HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
        timing_update_cpu_load();

        if (AudioTaskHandle != NULL) {
            task_stack_hwm_audio = (uint32_t)uxTaskGetStackHighWaterMark((TaskHandle_t)AudioTaskHandle);
        }
        if (LinkTaskHandle != NULL) {
            task_stack_hwm_link = (uint32_t)uxTaskGetStackHighWaterMark((TaskHandle_t)LinkTaskHandle);
        }
        task_stack_hwm_stats = (uint32_t)uxTaskGetStackHighWaterMark(NULL);

        if (task_demo_mode == DEMO_MODE_NORMAL) {
            osDelay(100);
        } else {
            /* T33 Busy mode: 10 slices of (9 ms DWT busy-wait + osDelay(1)) = ~100 ms period
               while driving CPU load near ~90-100%. */
            for (uint32_t slice = 0U; slice < 10U; slice++) {
                advance_demo_mode_if_requested();
                uint32_t burn_start = DWT->CYCCNT;
                while ((DWT->CYCCNT - burn_start) < (9000UL * TIMING_CYCLES_PER_US)) {
                    /* Deliberate low-priority CPU burn to prove priority preemption. */
                }
                osDelay(1);
            }
        }
    }
}
