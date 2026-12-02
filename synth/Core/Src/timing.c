#include "timing.h"

volatile timing_stats_t g_timing_stats = {0};
volatile uint8_t timing_reset_max_req = 0U;
volatile uint8_t timing_fault_inject_enable = 0U;

void timing_maybe_inject_fault(void)
{
    static uint32_t fault_block_counter = 0U;

    if (timing_fault_inject_enable == 0U) {
        fault_block_counter = 0U;
        return;
    }

    fault_block_counter++;
    if (fault_block_counter >= TIMING_FAULT_PERIOD_BLOCKS) {
        fault_block_counter = 0U;
        uint32_t start = DWT->CYCCNT;
        while ((DWT->CYCCNT - start) < TIMING_FAULT_WAIT_CYCLES) {
            /* Deliberate 1.5 ms overrun to prove T16 underrun detection. */
        }
    }
}

void timing_dwt_init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0U;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void timing_record_render(uint32_t start_cycles, uint32_t end_cycles)
{
    /* Unsigned subtraction stays exact across 32-bit wraparound (~53.68 s at 80 MHz). */
    uint32_t elapsed = end_cycles - start_cycles;

    if (timing_reset_max_req != 0U) {
        g_timing_stats.render_max_cycles = 0U;
        timing_reset_max_req = 0U;
    }

    g_timing_stats.render_last_cycles = elapsed;
    if (elapsed > g_timing_stats.render_max_cycles) {
        g_timing_stats.render_max_cycles = elapsed;
    }

    uint32_t count = g_timing_stats.render_batch_count;
    if (count == 0U) {
        g_timing_stats.render_avg_cycles = elapsed;
    } else {
        /* 1/16 exponential moving average (integer, no float overhead). */
        uint32_t avg = g_timing_stats.render_avg_cycles;
        g_timing_stats.render_avg_cycles = avg - (avg >> 4) + (elapsed >> 4);
    }
    g_timing_stats.render_batch_count = count + 1U;
}
