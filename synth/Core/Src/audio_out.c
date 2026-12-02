#include "audio_out.h"
#include "main.h"
#include "sine.h"
#include "voices.h"
#include "tasks.h"
#include "FreeRTOS.h"
#include "task.h"

extern DAC_HandleTypeDef hdac1;
extern TIM_HandleTypeDef htim6;

/* Two halves of 48 samples. DMA plays this circular buffer continuously. */
static uint16_t audio_buffer[AUDIO_BUFFER_SAMPLES];

volatile uint32_t audio_active_half = 0U;

uint16_t *audio_out_half_ptr(uint32_t half_index)
{
    return (half_index == 0U) ? &audio_buffer[0] : &audio_buffer[AUDIO_BLOCK_SAMPLES];
}

void audio_out_start(void)
{
    sine_init();
    voices_init();

    /* Prefill both halves with clean silence (2048) before DMA starts. */
    voices_render(&audio_buffer[0], AUDIO_BLOCK_SAMPLES);
    voices_render(&audio_buffer[AUDIO_BLOCK_SAMPLES], AUDIO_BLOCK_SAMPLES);

    HAL_DAC_Start_DMA(&hdac1, DAC_CHANNEL_1,
                      (uint32_t *)audio_buffer, AUDIO_BUFFER_SAMPLES,
                      DAC_ALIGN_12B_R);
    HAL_TIM_Base_Start(&htim6);
}

/* First half finished playing -> AudioTask refills first half [0..47]. */
void HAL_DAC_ConvHalfCpltCallbackCh1(DAC_HandleTypeDef *hdac)
{
    BaseType_t higher_priority_woken = pdFALSE;
    (void)hdac;

    audio_active_half = 0U;
    HAL_GPIO_TogglePin(SCOPE_BATCH_GPIO_Port, SCOPE_BATCH_Pin);
    vTaskNotifyGiveFromISR((TaskHandle_t)AudioTaskHandle, &higher_priority_woken);
    portYIELD_FROM_ISR(higher_priority_woken);
}

/* Second half finished playing -> AudioTask refills second half [48..95]. */
void HAL_DAC_ConvCpltCallbackCh1(DAC_HandleTypeDef *hdac)
{
    BaseType_t higher_priority_woken = pdFALSE;
    (void)hdac;

    audio_active_half = 1U;
    HAL_GPIO_TogglePin(SCOPE_BATCH_GPIO_Port, SCOPE_BATCH_Pin);
    vTaskNotifyGiveFromISR((TaskHandle_t)AudioTaskHandle, &higher_priority_woken);
    portYIELD_FROM_ISR(higher_priority_woken);
}
