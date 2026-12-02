#include "audio_out.h"
#include "main.h"
#include "sine.h"
#include "voices.h"
#include "audio_test.h"

extern DAC_HandleTypeDef hdac1;
extern TIM_HandleTypeDef htim6;

/* Two halves of 48 samples. DMA plays this buffer over and over. */
static uint16_t audio_buffer[AUDIO_BUFFER_SAMPLES];

volatile uint32_t audio_half_count = 0;
volatile uint32_t audio_full_count = 0;

/* Fill one half (48 samples) of the buffer.
   For now the test script plays notes; later AudioTask's event queue replaces it. */
static void audio_fill_half(uint16_t *half)
{
    audio_test_tick();
    voices_render(half, AUDIO_BLOCK_SAMPLES);
}

void audio_out_start(void)
{
    sine_init();
    voices_init();

    /* Fill both halves before starting so the first output is already valid. */
    audio_fill_half(&audio_buffer[0]);
    audio_fill_half(&audio_buffer[AUDIO_BLOCK_SAMPLES]);

    /* Start the DAC with DMA first, then the timer that triggers it. */
    HAL_DAC_Start_DMA(&hdac1, DAC_CHANNEL_1,
                      (uint32_t *)audio_buffer, AUDIO_BUFFER_SAMPLES,
                      DAC_ALIGN_12B_R);
    HAL_TIM_Base_Start(&htim6);
}

/* First half just finished playing, so refill it while the second half plays. */
void HAL_DAC_ConvHalfCpltCallbackCh1(DAC_HandleTypeDef *hdac)
{
    (void)hdac;
    HAL_GPIO_TogglePin(SCOPE_BATCH_GPIO_Port, SCOPE_BATCH_Pin);
    audio_half_count++;
    audio_fill_half(&audio_buffer[0]);
}

/* Second half just finished playing, so refill it while the first half plays. */
void HAL_DAC_ConvCpltCallbackCh1(DAC_HandleTypeDef *hdac)
{
    (void)hdac;
    HAL_GPIO_TogglePin(SCOPE_BATCH_GPIO_Port, SCOPE_BATCH_Pin);
    audio_full_count++;
    audio_fill_half(&audio_buffer[AUDIO_BLOCK_SAMPLES]);
}
