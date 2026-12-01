#ifndef AUDIO_OUT_H
#define AUDIO_OUT_H

#include <stdint.h>

#define AUDIO_BLOCK_SAMPLES   48U
#define AUDIO_BUFFER_SAMPLES  (2U * AUDIO_BLOCK_SAMPLES)

/* Half-buffer index selected by the latest DMA interrupt:
   0 = first half [0..47], 1 = second half [48..95]. */
extern volatile uint32_t audio_active_half;

/* T16 underrun-detection flags shared between DMA ISR and AudioTask. */
extern volatile uint8_t audio_busy;
extern volatile uint8_t audio_pending;

/* Initialize sine/voices, prefill both halves, and start DAC1 + DMA1 + TIM6.
   Call from AudioTask after the FreeRTOS scheduler has started. */
void audio_out_start(void);

/* Return pointer to the 48-sample half-buffer for half index (0 or 1). */
uint16_t *audio_out_half_ptr(uint32_t half_index);

#endif /* AUDIO_OUT_H */
