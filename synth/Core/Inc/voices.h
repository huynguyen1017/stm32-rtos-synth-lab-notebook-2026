#ifndef VOICES_H
#define VOICES_H

#include <stdint.h>

#define VOICE_COUNT  3U

/* Call once at startup. */
void voices_init(void);

/* Start note `key` (0-7).
   - a voice already playing this key restarts
   - else a free voice is used
   - else the oldest voice is stolen: it fades out over one batch,
     then the new note starts in the next batch. */
void voices_note_on(uint8_t key);

/* Stop the voice playing `key`. If no voice has this key (for example it
   was stolen), nothing happens. */
void voices_note_off(uint8_t key);

/* Stop every voice at once. */
void voices_all_off(void);

/* Make `count` DAC samples (one batch) into `out`.
   Output = 2048 + sum of the 3 voices, clamped to 0..4095. */
void voices_render(uint16_t *out, uint32_t count);

#endif /* VOICES_H */
