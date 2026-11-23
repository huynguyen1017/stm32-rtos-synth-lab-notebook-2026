
#include "link_loss.h"
#include <stddef.h>

/*
 * Initialize the communication link monitoring state.
 */
void LinkLoss_Init(
    LinkLossState *state,
    uint32_t current_time_ms)
{
    if (state == NULL)
    {
        return;
    }

    state->last_good_message_ms = current_time_ms;
    state->loss_count = 0U;
    state->is_lost = 0U;
}

/*
 * Called whenever a valid UART message is received.
 *
 * Updates the last-good-message timestamp.
 * If the link was previously lost, reports recovery.
 */
LinkLossResult LinkLoss_OnGoodMessage(
    LinkLossState *state,
    uint32_t current_time_ms)
{
    if (state == NULL)
    {
        return LINK_LOSS_NO_CHANGE;
    }

    state->last_good_message_ms = current_time_ms;

    if (state->is_lost != 0U)
    {
        state->is_lost = 0U;

        return LINK_LOSS_RECOVERED;
    }

    return LINK_LOSS_NO_CHANGE;
}

/*
 * Check whether communication has stopped
 * for more than 500 milliseconds.
 *
 * Call this function periodically from LinkTask.
 */
LinkLossResult LinkLoss_Check(
    LinkLossState *state,
    uint32_t current_time_ms)
{
    uint32_t elapsed_ms;

    if (state == NULL)
    {
        return LINK_LOSS_NO_CHANGE;
    }

    /*
     * A lost link must not repeatedly trigger
     * AllOff events or increment the loss counter.
     */
    if (state->is_lost != 0U)
    {
        return LINK_LOSS_NO_CHANGE;
    }

    /*
     * Unsigned subtraction handles timer wraparound.
     */
    elapsed_ms =
        current_time_ms - state->last_good_message_ms;

    if (elapsed_ms > LINK_LOSS_TIMEOUT_MS)
    {
        state->is_lost = 1U;
        state->loss_count++;

        return LINK_LOSS_DETECTED;
    }

    return LINK_LOSS_NO_CHANGE;
}
