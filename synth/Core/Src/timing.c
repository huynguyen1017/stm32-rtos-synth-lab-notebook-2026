#include "timing.h"
#include "FreeRTOS.h"
#include "task.h"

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

void timing_update_cpu_load(void)
{
    static uint8_t  initialized = 0U;
    static uint32_t prev_idle   = 0U;
    static uint32_t prev_total  = 0U;

    uint32_t idle_now;
    uint32_t total_now;

    taskENTER_CRITICAL();
    idle_now  = ulTaskGetIdleRunTimeCounter();
    total_now = DWT->CYCCNT;
    taskEXIT_CRITICAL();

    if (initialized == 0U) {
        prev_idle   = idle_now;
        prev_total  = total_now;
        initialized = 1U;
        return;
    }

    uint32_t delta_idle  = idle_now - prev_idle;
    uint32_t delta_total = total_now - prev_total;
    prev_idle  = idle_now;
    prev_total = total_now;

    if (delta_total == 0U) {
        return;
    }
    if (delta_idle > delta_total) {
        delta_idle = delta_total;
    }

    uint32_t busy = delta_total - delta_idle;
    uint16_t tenths = (uint16_t)(((uint64_t)busy * 1000ULL) / (uint64_t)delta_total);
    if (tenths > 1000U) {
        tenths = 1000U;
    }

    g_timing_stats.cpu_load_tenths  = tenths;
    g_timing_stats.cpu_load_percent = (float)tenths * 0.1f;
}
