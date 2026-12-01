/*
 * tasks.c — FreeRTOS task bodies (AudioTask, LinkTask, StatsTask) and event queue
 *
 * Brief overview:
 *   - AudioTask (osPriorityHigh, 512w): owns all voice/envelope/volume state, drains
 *     the 16-event queue each 1 ms batch, renders 48 samples, and records DWT cycles.
 *   - LinkTask (osPriorityAboveNormal, 256w): posts non-blocking Note/Volume events
 *     into AudioTask's queue (runs T14 chord+volume sequence until T26 UART RX merges).
 *   - StatsTask (osPriorityBelowNormal, 512w): blinks LD2 every 100 ms, computes
 *     idle-based CPU load (T17), and tracks task stack high-water marks (T11).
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
volatile uint32_t task_stack_hwm_audio = 0U;
volatile uint32_t task_stack_hwm_link  = 0U;
volatile uint32_t task_stack_hwm_stats = 0U;
volatile uint32_t task_dropped_events  = 0U;

/* 16-item single-producer / single-consumer event queue from LinkTask -> AudioTask. */
static QueueHandle_t audio_event_queue = NULL;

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
    /* Start DAC + DMA after scheduler start so AudioTaskHandle is valid on first IRQ. */
    audio_out_start();

    for (;;) {
        /* Sleep until DMA1_Channel3 ISR sends a task notification. */
        (void)ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        /* T16 flag order: mark busy BEFORE clearing pending to avoid race window. */
        audio_busy = 1U;
        __DMB();
        audio_pending = 0U;

        /* T15: measure full batch service time (queue drain + 48-sample synthesis). */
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
        /* Step volume across rounds to verify 1 ms glide through the queue. */
        (void)tasks_post_event(PROTOCOL_VOLUME, test_volumes[round % 3U]);
        round++;

        /* Stack C4 -> E4 -> G4 major triad, hold 1 s, then release all over 50 ms. */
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

/* StatsTask loop: 10 Hz heartbeat LED, CPU load calculation (T17), and stack check (T11). */
void tasks_stats_entry(void)
{
    for (;;) {
        HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
        timing_update_cpu_load();

        /* Sample stack high-water marks (words remaining; >= 25% of initial stack required). */
        if (AudioTaskHandle != NULL) {
            task_stack_hwm_audio = (uint32_t)uxTaskGetStackHighWaterMark((TaskHandle_t)AudioTaskHandle);
        }
        if (LinkTaskHandle != NULL) {
            task_stack_hwm_link = (uint32_t)uxTaskGetStackHighWaterMark((TaskHandle_t)LinkTaskHandle);
        }
        task_stack_hwm_stats = (uint32_t)uxTaskGetStackHighWaterMark(NULL);

        osDelay(100);
    }
}
