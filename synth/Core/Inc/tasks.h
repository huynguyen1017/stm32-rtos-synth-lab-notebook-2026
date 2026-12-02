#ifndef TASKS_H
#define TASKS_H

#include <stdint.h>
#include "cmsis_os.h"

/* Thread handles defined by CubeMX in main.c. */
extern osThreadId_t AudioTaskHandle;
extern osThreadId_t LinkTaskHandle;
extern osThreadId_t StatsTaskHandle;

/* Stack high-water marks in words (watch in Live Expressions; target >= 25% free). */
extern volatile uint32_t task_stack_hwm_audio;
extern volatile uint32_t task_stack_hwm_link;
extern volatile uint32_t task_stack_hwm_stats;

/* Task entry points called from StartAudioTask / StartLinkTask / StartStatsTask. */
void tasks_audio_entry(void);
void tasks_link_entry(void);
void tasks_stats_entry(void);

#endif /* TASKS_H */
