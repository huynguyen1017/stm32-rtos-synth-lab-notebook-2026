#ifndef TIMING_H
#define TIMING_H

#include <stdint.h>
#include "stm32l4xx.h"

/* 80 MHz SYSCLK -> 80 cycles per microsecond, 80,000 cycles per 1.000 ms batch.
   Target WCET: < 40,000 cycles (500 us, 50% of budget). */
#define TIMING_CPU_HZ              80000000UL
#define TIMING_CYCLES_PER_US       80UL
#define TIMING_WCET_TARGET_CYCLES  40000UL
#define TIMING_FAULT_WAIT_CYCLES   120000UL  /* 1.5 ms busy-wait for T16 fault test */
#define TIMING_FAULT_PERIOD_BLOCKS 1000UL    /* inject once every 1,000 batches (~1 s) */

/* Watch this struct in STM32CubeIDE Live Expressions (and read by StatsTask in T29). */
typedef struct {
    uint32_t render_last_cycles;
    uint32_t render_max_cycles;
    uint32_t render_avg_cycles;
    uint32_t render_batch_count;
    uint32_t underrun_count;
    uint16_t cpu_load_tenths;   /* 0..1000 (e.g. 237 = 23.7%, matches T29 packet) */
    float    cpu_load_percent;  /* 0.0..100.0 for Live Expressions readability */
} timing_stats_t;

extern volatile timing_stats_t g_timing_stats;

/* Set to 1 in Live Expressions to clear render_max_cycles between test cases. */
extern volatile uint8_t timing_reset_max_req;

/* T16 fault-test switch: set to 1 in Live Expressions to inject a 1.5 ms delay
   every 1,000th batch (~1 forced underrun per second). Set back to 0 for normal run. */
extern volatile uint8_t timing_fault_inject_enable;

/* Optional T16 fault injection: call in AudioTask before clearing audio_busy. */
void timing_maybe_inject_fault(void);

/* T17: call every 100 ms from StatsTask to update cpu_load_tenths & cpu_load_percent. */
void timing_update_cpu_load(void);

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
