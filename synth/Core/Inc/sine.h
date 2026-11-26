#ifndef SINE_H
#define SINE_H

#include <stdint.h>

#define SINE_TABLE_SIZE  1024U
#define SINE_STEP_A4     39378737U   /* 440 Hz at 47,990 Hz sample rate */

/* Fill the table once at startup (values -2047..+2047). */
void sine_init(void);

/* Make one sample: look up the sine at *phase, then advance *phase by step.
   Returns -2047..+2047. */
int16_t sine_next(uint32_t *phase, uint32_t step);

#endif /* SINE_H */
