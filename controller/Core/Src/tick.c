
#include "main.h"
#include "buttons.h"
#include "knob.h"

/* Called whenever a timer update interrupt occurs */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM6)
    {
        Buttons_Tick1ms();
        Knob_Tick1ms();
    }
}
