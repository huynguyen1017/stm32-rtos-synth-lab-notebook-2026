#include "audio_out.h"
#include "main.h"

extern DAC_HandleTypeDef hdac1;
extern TIM_HandleTypeDef htim6;

/* Two halves of 48 samples. DMA plays this buffer over and over. */
static uint16_t audio_buffer[AUDIO_BUFFER_SAMPLES];

volatile uint32_t audio_half_count = 0;
volatile uint32_t audio_full_count = 0;

void audio_out_start(void)
{
    /* T02 test signal: a ramp from 0 up to 4095 across all 96 samples. */
    for (uint32_t i = 0; i < AUDIO_BUFFER_SAMPLES; i++) {
        audio_buffer[i] = (uint16_t)((i * 4095U) / (AUDIO_BUFFER_SAMPLES - 1U));
    }

    /* Start the DAC with DMA first, then the timer that triggers it. */
    HAL_DAC_Start_DMA(&hdac1, DAC_CHANNEL_1,
                      (uint32_t *)audio_buffer, AUDIO_BUFFER_SAMPLES,
                      DAC_ALIGN_12B_R);
    HAL_TIM_Base_Start(&htim6);
}

/* Called by HAL when the first half of the buffer has finished playing. */
void HAL_DAC_ConvHalfCpltCallbackCh1(DAC_HandleTypeDef *hdac)
{
    (void)hdac;
    audio_half_count++;
}

/* Called by HAL when the second half has finished playing. */
void HAL_DAC_ConvCpltCallbackCh1(DAC_HandleTypeDef *hdac)
{
    (void)hdac;
    audio_full_count++;
}
