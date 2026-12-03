#include "voices.h"
#include "sine.h"
#include "notes.h"
#include "envelope.h"

typedef enum {
    VOICE_FREE = 0,
    VOICE_PLAYING,      /* envelope runs attack -> hold -> release */
    VOICE_STEALING      /* 1 ms fade-out, then the new note starts */
} voice_state_t;

typedef struct {
    voice_state_t state;
    uint8_t  key;        /* note 0-7 this voice belongs to (the NEW key while stealing) */
    uint8_t  pending;    /* STEALING only: 1 = start the new note after the fade,
                            0 = new note was released already, just go free */
    uint32_t phase;
    uint32_t step;       /* step being played right now */
    uint32_t next_step;  /* STEALING only: step to start after the fade */
    uint32_t age;        /* bigger = newer */
    envelope_t env;
} voice_t;

static voice_t voices[VOICE_COUNT];
static uint32_t age_counter;

/* Volume as a fraction 0.0-1.0. volume_now glides to volume_target over one batch. */
static float volume_target;
static float volume_now;

/* One sample from one voice, about +/-682 (a third of the DAC range).
   Kept separate so another sound generator (Karplus-Strong) can replace it. */
static int32_t voice_sample(voice_t *v)
{
    return (int32_t)sine_next(&v->phase, v->step) / 3;
}

/* Index of the voice that owns `key`, or -1 if none. */
static int32_t find_voice(uint8_t key)
{
    for (uint32_t i = 0; i < VOICE_COUNT; i++) {
        if (voices[i].state != VOICE_FREE && voices[i].key == key) {
            return (int32_t)i;
        }
    }
    return -1;
}

/* Voice to steal: the oldest one already fading out; if none, the oldest. */
static uint32_t pick_victim(void)
{
    int32_t best = -1;
    for (uint32_t i = 0; i < VOICE_COUNT; i++) {
        if (voices[i].env.state == ENV_RELEASE &&
            (best < 0 || voices[i].age < voices[best].age)) {
            best = (int32_t)i;
        }
    }
    if (best >= 0) {
        return (uint32_t)best;
    }
    uint32_t oldest = 0;
    for (uint32_t i = 1; i < VOICE_COUNT; i++) {
        if (voices[i].age < voices[oldest].age) {
            oldest = i;
        }
    }
    return oldest;
}

void voices_init(void)
{
    for (uint32_t i = 0; i < VOICE_COUNT; i++) {
        voices[i].state = VOICE_FREE;
        voices[i].key = 0;
        voices[i].pending = 0;
        voices[i].phase = 0;
        voices[i].step = 0;
        voices[i].next_step = 0;
        voices[i].age = 0;
        voices[i].env.state = ENV_OFF;
        voices[i].env.level = 0.0f;
        voices[i].env.rate = 0.0f;
    }
    age_counter = 0;
    volume_target = (float)VOLUME_DEFAULT / 255.0f;
    volume_now = volume_target;
}

void voices_note_on(uint8_t key)
{
    if (key >= NOTE_COUNT) {
        return;
    }

    /* 1. A voice already has this key: fade in again from its current level.
          The phase is kept, so the wave doesn't jump (no click). */
    int32_t v = find_voice(key);
    if (v >= 0) {
        if (voices[v].state == VOICE_STEALING) {
            voices[v].pending = 1;              /* new note is wanted again */
        } else {
            env_attack(&voices[v].env);
            voices[v].age = ++age_counter;
        }
        return;
    }

    /* 2. A free voice: start from silence. */
    for (uint32_t i = 0; i < VOICE_COUNT; i++) {
        if (voices[i].state == VOICE_FREE) {
            voices[i].state = VOICE_PLAYING;
            voices[i].key = key;
            voices[i].pending = 0;
            voices[i].phase = 0;
            voices[i].step = note_step[key];
            voices[i].env.level = 0.0f;
            env_attack(&voices[i].env);
            voices[i].age = ++age_counter;
            return;
        }
    }

    /* 3. Steal: old note fades out over 1 ms, then the new note starts. */
    uint32_t s = pick_victim();
    voices[s].state = VOICE_STEALING;
    voices[s].key = key;                /* a late NoteOff for the old key now matches nothing */
    voices[s].pending = 1;
    voices[s].next_step = note_step[key];
    env_release(&voices[s].env, ENV_STEAL_SAMPLES);
    voices[s].age = ++age_counter;
}

void voices_note_off(uint8_t key)
{
    int32_t v = find_voice(key);
    if (v < 0) {
        return;                         /* no voice has this key (e.g. stolen): ignore */
    }
    if (voices[v].state == VOICE_PLAYING) {
        env_release(&voices[v].env, ENV_RELEASE_SAMPLES);
    } else {
        voices[v].pending = 0;          /* new note released before it started */
    }
}

void voices_all_off(void)
{
    for (uint32_t i = 0; i < VOICE_COUNT; i++) {
        if (voices[i].state == VOICE_PLAYING) {
            env_release(&voices[i].env, ENV_RELEASE_SAMPLES);
        } else if (voices[i].state == VOICE_STEALING) {
            voices[i].pending = 0;
        }
    }
}

void voices_set_volume(uint8_t volume)
{
    volume_target = (float)volume / 255.0f;
}

void voices_render(uint16_t *out, uint32_t count)
{
    /* Glide: move the volume from where it is now to the target across this batch. */
    float volume_step = (volume_target - volume_now) / (float)count;

    for (uint32_t n = 0; n < count; n++) {
        int32_t mix = 0;

        for (uint32_t i = 0; i < VOICE_COUNT; i++) {
            voice_t *v = &voices[i];
            if (v->state == VOICE_FREE) {
                continue;
            }

            float level = env_next(&v->env);
            mix += (int32_t)((float)voice_sample(v) * level);

            /* Fade-out finished: free the voice, or start the stolen-for note. */
            if (v->env.state == ENV_OFF) {
                if (v->state == VOICE_STEALING && v->pending) {
                    v->state = VOICE_PLAYING;
                    v->phase = 0;
                    v->step = v->next_step;
                    v->env.level = 0.0f;
                    env_attack(&v->env);
                } else {
                    v->state = VOICE_FREE;
                }
            }
        }

        /* Volume scales only the moving part, so the center stays at 2048. */
        volume_now += volume_step;
        int32_t sum = 2048 + (int32_t)((float)mix * volume_now);

        /* Safety clamp (3 voices should never reach it). */
        if (sum < 0) {
            sum = 0;
        } else if (sum > 4095) {
            sum = 4095;
        }
        out[n] = (uint16_t)sum;
    }

    volume_now = volume_target;   /* land exactly on the target (no rounding drift) */
}

uint8_t voices_active_count(void)
{
    uint8_t count = 0U;
    for (uint32_t i = 0U; i < VOICE_COUNT; i++) {
        if (voices[i].state != VOICE_FREE) { count++; }
    }
    return count;
}
