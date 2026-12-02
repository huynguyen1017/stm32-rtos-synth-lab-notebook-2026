#ifndef TIMING_H
#define TIMING_H

#include <stdint.h>
#include "stm32l4xx.h"

/* 80 MHz SYSCLK -> 80 cycles per microsecond, 80,000 cycles per 1.000 ms batch.
   Target WCET: < 40,000 cycles (500 us, 50% of budget). */
#define TIMING_CPU_HZ              80000000UL
#define TIMING_CYCLES_PER_US       80UL
#define TIMING_WCET_TARGET_CYCLES  40000UL

/* Watch this struct in STM32CubeIDE Live Expressions (and read by StatsTask in T29). */
typedef struct {
    uint32_t render_last_cycles;
    uint32_t render_max_cycles;
    uint32_t render_avg_cycles;
    uint32_t render_batch_count;
} timing_stats_t;

extern volatile timing_stats_t g_timing_stats;

/* Set to 1 in Live Expressions to clear render_max_cycles between test cases. */
extern volatile uint8_t timing_reset_max_req;

/* Enable Cortex-M4 DWT->CYCCNT once at startup (before scheduler starts). */
void timing_dwt_init(void);

/* Read raw 32-bit cycle counter. */
static inline uint32_t timing_cycles_now(void)
{
    return DWT->CYCCNT;
}

/* Record one AudioTask batch render time using wrap-safe unsigned subtraction. */
void timing_record_render(uint32_t start_cycles, uint32_t end_cycles);

#endif /* TIMING_H */
