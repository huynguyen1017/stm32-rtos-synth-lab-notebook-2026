#include "tasks.h"
#include "main.h"
#include "audio_out.h"
#include "events.h"
#include "timing.h"
#include "voices.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

volatile uint32_t task_stack_hwm_audio = 0U;
volatile uint32_t task_stack_hwm_link  = 0U;
volatile uint32_t task_stack_hwm_stats = 0U;
volatile uint32_t task_dropped_events  = 0U;

static QueueHandle_t audio_event_queue = NULL;

void tasks_init_queues(void)
{
    audio_event_queue = xQueueCreate(AUDIO_EVENT_QUEUE_LENGTH, sizeof(synth_event_t));
    configASSERT(audio_event_queue != NULL);
}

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

void tasks_audio_entry(void)
{
    /* Only AudioTask ever touches voices, envelope, and volume. */
    audio_out_start();

    for (;;) {
        (void)ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        /* T16 ordering: set busy FIRST, then clear pending so no ISR can observe
           both flags clear while AudioTask is actively rendering. */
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

void tasks_link_entry(void)
{
    /* T14 test sequence (replaced by real USART1 link_rx + link_loss in T26/T27):
       C4 (0) -> 500 ms -> E4 (2) -> 500 ms -> G4 (4) -> 1 s -> NoteOff all -> 1 s. */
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

void tasks_stats_entry(void)
{
    for (;;) {
        HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
        timing_update_cpu_load();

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
