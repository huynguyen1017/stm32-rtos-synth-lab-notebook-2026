#include "voices.h"
#include "sine.h"
#include "notes.h"

typedef enum {
    VOICE_FREE = 0,
    VOICE_PLAYING,
    VOICE_STEALING      /* fading out; the new note starts in the next batch */
} voice_state_t;

typedef struct {
    voice_state_t state;
    uint8_t  key;           /* note 0-7 this voice belongs to (the NEW key while stealing) */
    uint8_t  cancel_start;  /* STEALING only: 1 = new note was released, go free after the fade */
    uint32_t phase;
    uint32_t step;          /* step being played right now */
    uint32_t next_step;     /* STEALING only: step to start after the fade */
    uint32_t age;           /* bigger = newer */
} voice_t;

static voice_t voices[VOICE_COUNT];
static uint32_t age_counter;

/* One sample from one voice, about +/-682 (a third of the DAC range).
   Kept separate so another sound generator (Karplus-Strong) can replace it. */
static int32_t voice_sample(voice_t *v)
{
    return (int32_t)sine_next(&v->phase, v->step) / 3;
}

void voices_init(void)
{
    for (uint32_t i = 0; i < VOICE_COUNT; i++) {
        voices[i].state = VOICE_FREE;
        voices[i].key = 0;
        voices[i].cancel_start = 0;
        voices[i].phase = 0;
        voices[i].step = 0;
        voices[i].next_step = 0;
        voices[i].age = 0;
    }
    age_counter = 0;
}

void voices_note_on(uint8_t key)
{
    if (key >= NOTE_COUNT) {
        return;
    }

    /* 1. A voice already has this key. */
    for (uint32_t i = 0; i < VOICE_COUNT; i++) {
        if (voices[i].state != VOICE_FREE && voices[i].key == key) {
            if (voices[i].state == VOICE_STEALING) {
                voices[i].cancel_start = 0;     /* the new note is wanted again */
            } else {
                voices[i].phase = 0;            /* restart */
                voices[i].age = ++age_counter;
            }
            return;
        }
    }

    /* 2. A free voice. */
    for (uint32_t i = 0; i < VOICE_COUNT; i++) {
        if (voices[i].state == VOICE_FREE) {
            voices[i].state = VOICE_PLAYING;
            voices[i].key = key;
            voices[i].cancel_start = 0;
            voices[i].phase = 0;
            voices[i].step = note_step[key];
            voices[i].age = ++age_counter;
            return;
        }
    }

    /* 3. Steal the oldest voice. */
    uint32_t oldest = 0;
    for (uint32_t i = 1; i < VOICE_COUNT; i++) {
        if (voices[i].age < voices[oldest].age) {
            oldest = i;
        }
    }
    voices[oldest].state = VOICE_STEALING;      /* keeps playing its old pitch, fading out */
    voices[oldest].key = key;                   /* a late NoteOff for the old key now matches nothing */
    voices[oldest].cancel_start = 0;
    voices[oldest].next_step = note_step[key];
    voices[oldest].age = ++age_counter;
}

void voices_note_off(uint8_t key)
{
    for (uint32_t i = 0; i < VOICE_COUNT; i++) {
        if (voices[i].state != VOICE_FREE && voices[i].key == key) {
            if (voices[i].state == VOICE_PLAYING) {
                voices[i].state = VOICE_FREE;   /* T08 will add the 50 ms release */
            } else {
                voices[i].cancel_start = 1;     /* new note released before it started */
            }
            return;
        }
    }
    /* No voice has this key (for example it was stolen): ignore. */
}

void voices_all_off(void)
{
    for (uint32_t i = 0; i < VOICE_COUNT; i++) {
        voices[i].state = VOICE_FREE;
    }
}

void voices_render(uint16_t *out, uint32_t count)
{
    for (uint32_t n = 0; n < count; n++) {
        int32_t sum = 2048;

        for (uint32_t i = 0; i < VOICE_COUNT; i++) {
            if (voices[i].state == VOICE_FREE) {
                continue;
            }
            int32_t s = voice_sample(&voices[i]);
            if (voices[i].state == VOICE_STEALING) {
                /* Fade from full to about 0 across the batch. */
                s = (s * (int32_t)(count - n)) / (int32_t)count;
            }
            sum += s;
        }

        /* Safety clamp (3 voices should never reach it). */
        if (sum < 0) {
            sum = 0;
        } else if (sum > 4095) {
            sum = 4095;
        }
        out[n] = (uint16_t)sum;
    }

    /* End of batch: finish any steals. */
    for (uint32_t i = 0; i < VOICE_COUNT; i++) {
        if (voices[i].state == VOICE_STEALING) {
            if (voices[i].cancel_start) {
                voices[i].state = VOICE_FREE;
            } else {
                voices[i].state = VOICE_PLAYING;
                voices[i].phase = 0;
                voices[i].step = voices[i].next_step;
            }
        }
    }
}
