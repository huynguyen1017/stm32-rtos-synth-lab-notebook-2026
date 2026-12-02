
#include "knob.h"
#include "main.h"
#include "outbox.h"

/* ADC1 is initialized in main.c */
extern ADC_HandleTypeDef hadc1;

/* Variables for debugger verification */
volatile uint32_t g_volume_event_count = 0U;
volatile uint16_t g_volume_last_sent = 0U;

/* ADC sampling state */
static uint8_t tick_counter = 0U;
static volatile uint8_t adc_busy = 0U;

/* Store the last four volume readings */
static uint8_t volume_samples[4] = {0};
static uint8_t sample_index = 0U;
static uint8_t sample_count = 0U;
static uint16_t sample_sum = 0U;

/* Smoothed volume value for debugging */
volatile uint8_t g_volume_smoothed = 0U;
static uint8_t volume_sent_once = 0U;

/* Initialize volume monitoring */
void Knob_Init(void)
{
    tick_counter = 0U;
    adc_busy = 0U;

    g_volume_event_count = 0U;
    g_volume_last_sent = 0U;
    volume_sent_once = 0U;

    /* Calibrate ADC1 before taking readings */
    if (HAL_ADCEx_Calibration_Start(&hadc1,
                                   ADC_SINGLE_ENDED) != HAL_OK)
    {
        Error_Handler();
    }
}

/* Called every 1 ms by TIM6 */
void Knob_Tick1ms(void)
{
    tick_counter++;

    if (tick_counter >= KNOB_SAMPLE_INTERVAL_MS)
    {
        tick_counter = 0U;

        if (adc_busy == 0U)
        {
            if (HAL_ADC_Start_IT(&hadc1) == HAL_OK)
            {
                adc_busy = 1U;
            }
        }
    }
}

/* Called when an ADC conversion is complete */
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    if (hadc->Instance != ADC1)
    {
        return;
    }

    /* Convert the 12-bit ADC reading to 8-bit volume */
    uint16_t raw_value = (uint16_t)HAL_ADC_GetValue(hadc);
    uint8_t volume = (uint8_t)(raw_value >> 4);

    /* Remove the oldest reading when the buffer is full */
    if (sample_count == 4U)
    {
        sample_sum -= volume_samples[sample_index];
    }
    else
    {
        sample_count++;
    }

    /* Store the newest reading */
    volume_samples[sample_index] = volume;
    sample_sum += volume;

    sample_index++;
    if (sample_index >= 4U)
    {
        sample_index = 0U;
    }

    /* Average the last four readings */

    if (sample_count == 4U)
    {
        g_volume_smoothed = (uint8_t)(sample_sum / 4U);

        /* Queue the initial volume once */
        if (volume_sent_once == 0U)
        {
            if (Outbox_PushVolumeFromISR(g_volume_smoothed) != 0U)
            {
                g_volume_last_sent = g_volume_smoothed;
                g_volume_event_count++;
                volume_sent_once = 1U;
            }
        }

        else
        {
            /* Calculate the difference from the last queued volume */
            int16_t difference = (int16_t)g_volume_smoothed
                               - (int16_t)g_volume_last_sent;

            if (difference < 0)
            {
                difference = -difference;
            }

            /* Report changes greater than 2, and endpoint changes */
            if ((difference > KNOB_THRESHOLD) ||
                (((g_volume_smoothed == 0U) ||
                  (g_volume_smoothed == KNOB_VOLUME_MAX)) &&
                 (g_volume_smoothed != g_volume_last_sent)))
            {
                if (Outbox_PushVolumeFromISR(g_volume_smoothed) != 0U)
                {
                    g_volume_last_sent = g_volume_smoothed;
                    g_volume_event_count++;
                }
            }
        }

    }

    /* Allow the next ADC conversion */
    adc_busy = 0U;
}
