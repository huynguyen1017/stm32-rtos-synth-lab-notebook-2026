#include "tasks.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"

volatile uint32_t task_stack_hwm_audio = 0;
volatile uint32_t task_stack_hwm_link  = 0;
volatile uint32_t task_stack_hwm_stats = 0;

void tasks_audio_entry(void)
{
    /* T11 stub: audio still runs inside the DMA callback until T13. */
    for (;;) {
        (void)ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    }
}

void tasks_link_entry(void)
{
    /* T11 stub: event queue and test sequence are connected in T14. */
    for (;;) {
        (void)ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    }
}

void tasks_stats_entry(void)
{
    for (;;) {
        HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);

        if (AudioTaskHandle != NULL) {
            task_stack_hwm_audio = (uint32_t)uxTaskGetStackHighWaterMark((TaskHandle_t)AudioTaskHandle);
        }
        if (LinkTaskHandle != NULL) {
            task_stack_hwm_link = (uint32_t)uxTaskGetStackHighWaterMark((TaskHandle_t)LinkTaskHandle);
        }
        task_stack_hwm_stats = (uint32_t)uxTaskGetStackHighWaterMark(NULL);

        osDelay(100);
    }
}
