#include "sine.h"
#include <math.h>

static int16_t sine_table[SINE_TABLE_SIZE];

void sine_init(void)
{
    for (uint32_t i = 0; i < SINE_TABLE_SIZE; i++) {
        float angle = 6.28318530718f * (float)i / (float)SINE_TABLE_SIZE;
        sine_table[i] = (int16_t)lroundf(2047.0f * sinf(angle));
    }
}

int16_t sine_next(uint32_t *phase, uint32_t step)
{
    int16_t value = sine_table[*phase >> 22];   /* top 10 bits = index 0..1023 */
    *phase += step;                             /* wraps by itself at 2^32 */
    return value;
}
