
#include "main.h"
#include "buttons.h"
#include "knob.h"
#include "link.h"

/* Called whenever a timer update interrupt occurs */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM6)
    {
        /* Check button debouncing every 1 ms */
        Buttons_Tick1ms();

        /* Schedule volume readings every 10 ms */
        Knob_Tick1ms();

        /* Send the next event if USART1 is idle */
        Link_TrySend();
    }
}
