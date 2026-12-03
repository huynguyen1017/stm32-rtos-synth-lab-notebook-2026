#ifndef VOICES_H
#define VOICES_H

#include <stdint.h>

#define VOICE_COUNT     3U
#define VOLUME_DEFAULT  128U   /* used until the first Volume message arrives */

/* Rule: call these functions only from the same place that calls
   voices_render() (now the DMA callbacks, later AudioTask), never from
   another interrupt or task. */

/* Call once at startup. */
void voices_init(void);
/* Read only from AudioTask, after render. */
uint8_t voices_active_count(void);

/* Start note `key` (0-7) with a 5 ms fade-in.
   - a voice already playing this key fades in again from its current level
   - else a free voice is used
   - else a voice is stolen (one already fading out first, else the oldest):
     it fades out over 1 ms, then the new note starts. */
void voices_note_on(uint8_t key);

/* Fade out the voice playing `key` over 50 ms. If no voice has this key
   (for example it was stolen), nothing happens. */
void voices_note_off(uint8_t key);

/* Fade out every voice over 50 ms. */
void voices_all_off(void);

/* Set the volume 0-255 (0 = silent, 255 = full). The change glides over
   the next batch (1 ms) so it doesn't click. */
void voices_set_volume(uint8_t volume);

/* Make `count` DAC samples into `out`.
   Output = 2048 + (sum of the 3 voices) x volume/255, clamped to 0..4095. */
void voices_render(uint16_t *out, uint32_t count);

#endif /* VOICES_H */
