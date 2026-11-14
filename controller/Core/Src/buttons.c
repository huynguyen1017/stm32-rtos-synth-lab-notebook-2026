
#include "buttons.h"
#include "main.h"

/* Store interrupt information for all 8 piano buttons */
ButtonEdgeRecord g_button_edges[BUTTON_COUNT] = {0};

/* Called whenever a configured button interrupt occurs */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    uint8_t button_index;

    switch (GPIO_Pin)
    {
        case GPIO_PIN_0: button_index = 0; break;  /* C4 */
        case GPIO_PIN_1: button_index = 1; break;  /* D4 */
        case GPIO_PIN_2: button_index = 2; break;  /* E4 */
        case GPIO_PIN_4: button_index = 3; break;  /* F4 */
        case GPIO_PIN_5: button_index = 4; break;  /* G4 */
        case GPIO_PIN_6: button_index = 5; break;  /* A4 */
        case GPIO_PIN_7: button_index = 6; break;  /* B4 */
        case GPIO_PIN_8: button_index = 7; break;  /* C5 */
        default: return;
    }

    g_button_edges[button_index].edge_count++;
    g_button_edges[button_index].last_change_ms = HAL_GetTick();
}
