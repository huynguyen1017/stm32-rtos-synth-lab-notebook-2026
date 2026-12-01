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

/* Create RTOS queues before osKernelStart() (called from main.c RTOS_QUEUES). */
void tasks_init_queues(void);

/* Non-blocking post (timeout = 0) from LinkTask into AudioTask's event queue.
   Returns 1 on success, 0 if queue was full (increments task_dropped_events). */
uint8_t tasks_post_event(uint8_t type, uint8_t value);

/* Task entry points called from StartAudioTask / StartLinkTask / StartStatsTask. */
void tasks_audio_entry(void);
void tasks_link_entry(void);
void tasks_stats_entry(void);

#endif /* TASKS_H */
