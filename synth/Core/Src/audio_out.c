/*
 * audio_out.c — DAC1 + DMA1_Channel3 + TIM6 circular double-buffer driver
 *
 * Brief overview:
 *   - Maintains a 96-sample circular buffer split into two 48-sample (1.0002 ms) halves.
 *   - TIM6 triggers DAC1 at 47,990.40 Hz (80 MHz / 1667).
 *   - DMA half-complete and full-complete callbacks check T16 underrun flags,
 *     toggle PA8 (SCOPE_BATCH / D7) for T05 timing proof, and wake AudioTask via
 *     FreeRTOS direct-to-task notification (T13).
 */
#include "audio_out.h"
#include "main.h"
#include "sine.h"
#include "voices.h"
#include "tasks.h"
#include "timing.h"
#include "FreeRTOS.h"
#include "task.h"

extern DAC_HandleTypeDef hdac1;
extern TIM_HandleTypeDef htim6;

/* Circular 96-sample buffer: [0..47] = first half, [48..95] = second half. */
static uint16_t audio_buffer[AUDIO_BUFFER_SAMPLES];

/* Half index most recently requested by DMA (0 = first half, 1 = second half). */
volatile uint32_t audio_active_half = 0U;

/* T16 real-time deadline flags shared between DMA ISR and AudioTask. */
volatile uint8_t  audio_busy        = 0U;
volatile uint8_t  audio_pending     = 0U;

/* Return pointer to the 48-sample slice that AudioTask must refill next. */
uint16_t *audio_out_half_ptr(uint32_t half_index)
{
    return (half_index == 0U) ? &audio_buffer[0] : &audio_buffer[AUDIO_BLOCK_SAMPLES];
}

/* Initialize sine lookup table, voice pool, prefill silence, and start DAC+DMA+TIM6. */
void audio_out_start(void)
{
    sine_init();
    voices_init();
    audio_busy = 0U;
    audio_pending = 0U;

    /* Prefill both halves with DC midpoint (2048) so startup never outputs garbage. */
    voices_render(&audio_buffer[0], AUDIO_BLOCK_SAMPLES);
    voices_render(&audio_buffer[AUDIO_BLOCK_SAMPLES], AUDIO_BLOCK_SAMPLES);

    /* Start circular DMA transfer first, then start TIM6 trigger clock. */
    HAL_DAC_Start_DMA(&hdac1, DAC_CHANNEL_1,
                      (uint32_t *)audio_buffer, AUDIO_BUFFER_SAMPLES,
                      DAC_ALIGN_12B_R);
    HAL_TIM_Base_Start(&htim6);
}

/* Minimal ISR helper: check T16 underrun, toggle PA8, and notify AudioTask. */
static void audio_dma_notify(uint32_t half_index)
{
    BaseType_t higher_priority_woken = pdFALSE;

    /* T16: if AudioTask is still busy or hasn't woken from the previous IRQ, count underrun. */
    if ((audio_busy != 0U) || (audio_pending != 0U)) {
        g_timing_stats.underrun_count++;
    }
    audio_pending = 1U;

    /* T13 + T05: record finished half, flip PA8 batch marker, wake AudioTask immediately. */
    audio_active_half = half_index;
    HAL_GPIO_TogglePin(SCOPE_BATCH_GPIO_Port, SCOPE_BATCH_Pin);
    vTaskNotifyGiveFromISR((TaskHandle_t)AudioTaskHandle, &higher_priority_woken);
    portYIELD_FROM_ISR(higher_priority_woken);
}

/* DMA half-transfer ISR callback: first 48 samples finished playing. */
void HAL_DAC_ConvHalfCpltCallbackCh1(DAC_HandleTypeDef *hdac)
{
    (void)hdac;
    audio_dma_notify(0U);
}

/* DMA transfer-complete ISR callback: second 48 samples finished playing. */
void HAL_DAC_ConvCpltCallbackCh1(DAC_HandleTypeDef *hdac)
{
    (void)hdac;
    audio_dma_notify(1U);
}
