#ifndef AUDIO_OUT_H
#define AUDIO_OUT_H

#include <stdint.h>

#define AUDIO_BLOCK_SAMPLES   48
#define AUDIO_BUFFER_SAMPLES  (2 * AUDIO_BLOCK_SAMPLES)

/* Count how many times each DMA interrupt has fired (watch in Live Expressions). */
extern volatile uint32_t audio_half_count;
extern volatile uint32_t audio_full_count;

void audio_out_start(void);

#endif /* AUDIO_OUT_H */
