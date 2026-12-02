
#include "main.h"
#include "buttons.h"
#include "knob.h"
#include "link.h"
#include "outbox.h"

/* Heartbeat interval: 100 timer ticks = 100 ms */
#define HEARTBEAT_INTERVAL_MS 100U

/* Heartbeat timer counter */
static uint8_t heartbeat_tick_count = 0U;

/* Called every 1 ms by TIM6 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM6)
    {
        /* Process button debouncing */
        Buttons_Tick1ms();

        /* Schedule volume ADC readings */
        Knob_Tick1ms();

        /* Count 1 ms timer ticks */
        heartbeat_tick_count++;

        if (heartbeat_tick_count >= HEARTBEAT_INTERVAL_MS)
        {
            heartbeat_tick_count = 0U;

            /* Queue heartbeat: type 4, value 0 */
            Outbox_PushFromISR(0U, HEARTBEAT_EVENT);
        }

        /* Start UART transmission if idle */
        Link_TrySend();
    }
}
