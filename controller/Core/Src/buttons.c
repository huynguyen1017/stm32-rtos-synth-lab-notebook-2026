
#include "buttons.h"
#include "main.h"
#include "outbox.h"

/* Store interrupt information for all 8 piano buttons */
ButtonEdgeRecord g_button_edges[BUTTON_COUNT] = {0};

/* GPIO pins assigned to the eight piano buttons */
static const uint16_t button_pins[BUTTON_COUNT] =
{
    GPIO_PIN_0, GPIO_PIN_1, GPIO_PIN_2, GPIO_PIN_4,
    GPIO_PIN_5, GPIO_PIN_6, GPIO_PIN_7, GPIO_PIN_8
};

/* Initialize the state of every button */
void Buttons_Init(void)
{
    for (uint8_t i = 0; i < BUTTON_COUNT; i++)
    {
        uint8_t pressed =
            (HAL_GPIO_ReadPin(GPIOB, button_pins[i]) == GPIO_PIN_RESET)
            ? 1U : 0U;

        g_button_edges[i].edge_count = 0U;
        g_button_edges[i].last_change_ms = 0U;

        g_button_edges[i].confirmed_pressed = pressed;
        g_button_edges[i].candidate_pressed = pressed;
        g_button_edges[i].steady_count = 0U;
        g_button_edges[i].changing = 0U;

        g_button_edges[i].confirmed_press_count = 0U;
        g_button_edges[i].confirmed_release_count = 0U;
    }
}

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
    g_button_edges[button_index].changing = 1U;
}

/* Check changing buttons every 1 ms */
void Buttons_Tick1ms(void)
{
    for (uint8_t i = 0; i < BUTTON_COUNT; i++)
    {
        ButtonEdgeRecord *button = &g_button_edges[i];

        if (button->changing == 0U)
        {
            continue;
        }

        uint8_t pressed =
            (HAL_GPIO_ReadPin(GPIOB, button_pins[i]) == GPIO_PIN_RESET)
            ? 1U : 0U;

        if (pressed == button->candidate_pressed)
        {
            if (button->steady_count < BUTTON_DEBOUNCE_MS)
            {
                button->steady_count++;
            }
        }
        else
        {
            button->candidate_pressed = pressed;
            button->steady_count = 0U;
        }

        if (button->steady_count >= BUTTON_DEBOUNCE_MS)
        {
            if (button->candidate_pressed != button->confirmed_pressed)
            {
                button->confirmed_pressed = button->candidate_pressed;


                if (button->confirmed_pressed == 1U)
                {
                    button->confirmed_press_count++;
                    Outbox_PushFromISR(i, NOTE_ON);
                }
                else
                {
                    button->confirmed_release_count++;
                    Outbox_PushFromISR(i, NOTE_OFF);
                }
            }

            button->changing = 0U;
        }
    }
}
