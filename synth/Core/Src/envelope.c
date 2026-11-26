#include "envelope.h"

void env_attack(envelope_t *e)
{
    /* Rise from wherever the level is now (no jump). */
    e->state = ENV_ATTACK;
    e->rate = 1.0f / (float)ENV_ATTACK_SAMPLES;
}

void env_release(envelope_t *e, uint32_t samples)
{
    if (e->state == ENV_OFF) {
        return;                 /* already silent */
    }
    /* Fall from wherever the level is now (no jump). */
    e->state = ENV_RELEASE;
    e->rate = 1.0f / (float)samples;
}

float env_next(envelope_t *e)
{
    float out = e->level;

    switch (e->state) {
    case ENV_ATTACK:
        e->level += e->rate;
        if (e->level >= 1.0f) {
            e->level = 1.0f;
            e->state = ENV_HOLD;
        }
        break;

    case ENV_RELEASE:
        e->level -= e->rate;
        if (e->level <= 0.0f) {
            e->level = 0.0f;
            e->state = ENV_OFF; /* voice can now be freed */
        }
        break;

    default:                    /* ENV_HOLD and ENV_OFF: level stays the same */
        break;
    }

    return out;
}
