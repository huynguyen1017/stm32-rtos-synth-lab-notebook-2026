#ifndef BUTTONS_H_
#define BUTTONS_H_

#include <stdint.h>

#define BUTTON_COUNT 8U

typedef struct
{
    volatile uint32_t edge_count;
    volatile uint32_t last_change_ms;
} ButtonEdgeRecord;

extern ButtonEdgeRecord g_button_edges[BUTTON_COUNT];

#endif /* BUTTONS_H_ */
