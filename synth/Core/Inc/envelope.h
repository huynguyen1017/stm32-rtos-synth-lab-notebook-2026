#ifndef ENVELOPE_H
#define ENVELOPE_H

#include <stdint.h>

/* Fade lengths in samples (47,990 samples = 1 s). */
#define ENV_ATTACK_SAMPLES   240U    /* 5 ms fade-in */
#define ENV_RELEASE_SAMPLES  2400U   /* 50 ms fade-out */
#define ENV_STEAL_SAMPLES    48U     /* 1 ms fade-out for a stolen voice */

typedef enum {
    ENV_OFF = 0,     /* silent, voice is free */
    ENV_ATTACK,      /* fading in */
    ENV_HOLD,        /* full volume while the key is held */
    ENV_RELEASE      /* fading out */
} env_state_t;

typedef struct {
    env_state_t state;
    float level;     /* 0.0 = silent, 1.0 = full */
    float rate;      /* how much level changes each sample */
} envelope_t;

/* Start (or restart) the fade-in from the current level. */
void env_attack(envelope_t *e);

/* Start the fade-out from the current level.
   `samples` = how long a fade from full to 0 would take
   (ENV_RELEASE_SAMPLES for a normal NoteOff, ENV_STEAL_SAMPLES for a steal). */
void env_release(envelope_t *e, uint32_t samples);

/* Return this sample's level, then move one sample forward. */
float env_next(envelope_t *e);

#endif /* ENVELOPE_H */
