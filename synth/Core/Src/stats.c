#include "main.h"
#include "stats.h"
#include "stats_packet.h"
#include "timing.h"
#include "tasks.h"
#include "FreeRTOS.h"
#include "task.h"

extern UART_HandleTypeDef huart2;
static uint8_t frame[STATS_FRAME_SIZE];
static volatile uint8_t tx_busy;
static uint16_t sequence;
volatile uint32_t stats_tx_missed;

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart == &huart2) { tx_busy = 0U; }
}

void stats_send(void)
{
    /* Frame storage is static and never reused during DMA. */
    if (tx_busy != 0U && huart2.gState != HAL_UART_STATE_READY) {
        stats_tx_missed++;
        sequence++;
        return;
    }
    tx_busy = 0U;
    StatsSnapshot s;
    taskENTER_CRITICAL();
    s.seq = sequence++;
    s.last = g_timing_stats.render_last_cycles;
    s.max = g_timing_stats.render_max_cycles;
    s.cpu = g_timing_stats.cpu_load_tenths;
    s.underruns = g_timing_stats.underrun_count;
    s.good = task_good_msgs;
    s.bad = (uint16_t)task_bad_msgs;
    s.overruns = (uint16_t)task_uart_overruns;
    s.losses = (uint16_t)task_link_losses;
    s.dropped = (uint16_t)task_dropped_events;
    s.flags = tasks_get_demo_flags() | (task_link_lost ? 1U : 0U);
    s.voices = task_active_voices;
    taskEXIT_CRITICAL();
    stats_encode(frame, &s);
    tx_busy = 1U;
    if (HAL_UART_Transmit_DMA(&huart2, frame, sizeof(frame)) != HAL_OK) {
        tx_busy = 0U;
        stats_tx_missed++;
    }
}
