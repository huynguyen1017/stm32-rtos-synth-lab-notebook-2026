#ifndef TASKS_H
#define TASKS_H

#include <stdint.h>
#include "cmsis_os.h"

#define AUDIO_EVENT_QUEUE_LENGTH 16U

/* Thread handles defined by CubeMX in main.c. */
extern osThreadId_t AudioTaskHandle;
extern osThreadId_t LinkTaskHandle;
extern osThreadId_t StatsTaskHandle;

/* Stack high-water marks in words (watch in Live Expressions; target >= 25% free). */
extern volatile uint32_t task_stack_hwm_audio;
extern volatile uint32_t task_stack_hwm_link;
extern volatile uint32_t task_stack_hwm_stats;

/* Incremented whenever LinkTask tries to post to a full audio event queue. */
extern volatile uint32_t task_dropped_events;
extern volatile uint32_t task_uart_rx_faults;
extern volatile uint8_t task_link_lost;
extern volatile uint32_t task_good_msgs, task_bad_msgs, task_uart_overruns, task_link_losses;
extern volatile uint8_t task_active_voices;

/* Create RTOS queues before osKernelStart() (called from main.c RTOS_QUEUES). */
void tasks_init_queues(void);

/* Non-blocking post (timeout = 0) from LinkTask into AudioTask's event queue.
   Returns 1 on success, 0 if queue was full (increments task_dropped_events). */
uint8_t tasks_post_event(uint8_t type, uint8_t value);

/* T33 demo modes cycled by short press (< 2 s) on blue button B1 (PC13):
   0 = Normal, 1 = Busy StatsTask, 2 = Busy StatsTask + Low AudioTask priority. */
typedef enum {
    DEMO_MODE_NORMAL = 0,
    DEMO_MODE_BUSY = 1,
    DEMO_MODE_BUSY_LOW_AUDIO = 2
} demo_mode_t;

#define STATS_FLAG_DEMO_BUSY       (1U << 1)  /* T33 bit 1: StatsTask busy burn active */
#define STATS_FLAG_DEMO_LOW_AUDIO  (1U << 2)  /* T33 bit 2: AudioTask priority lowered */

extern volatile demo_mode_t task_demo_mode;
extern volatile uint8_t     task_long_press_link_test_req; /* T31 2 s long-press hook */

/* Return T33 stats packet flag bits (bit 1 = busy, bit 2 = low AudioTask). */
uint8_t tasks_get_demo_flags(void);

/* Task entry points called from StartAudioTask / StartLinkTask / StartStatsTask. */
void tasks_audio_entry(void);
void tasks_link_entry(void);
void tasks_stats_entry(void);

#endif /* TASKS_H */
