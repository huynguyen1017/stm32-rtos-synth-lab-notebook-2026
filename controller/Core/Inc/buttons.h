
#ifndef BUTTONS_H_
#define BUTTONS_H_

#include <stdint.h>

#define BUTTON_COUNT 8U
#define BUTTON_DEBOUNCE_MS 5U

typedef struct
{
    /* Existing C2 interrupt information */
    volatile uint32_t edge_count;
    volatile uint32_t last_change_ms;

    /* C3 debounce state */
    volatile uint8_t confirmed_pressed;
    volatile uint8_t candidate_pressed;
    volatile uint8_t steady_count;
    volatile uint8_t changing;

    /* Counters for testing */
    volatile uint32_t confirmed_press_count;
    volatile uint32_t confirmed_release_count;

} ButtonEdgeRecord;

extern ButtonEdgeRecord g_button_edges[BUTTON_COUNT];

void Buttons_Init(void);
void Buttons_Tick1ms(void);

#endif /* BUTTONS_H_ */
