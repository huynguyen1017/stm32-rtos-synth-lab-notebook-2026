
#ifndef LINK_LOSS_H_
#define LINK_LOSS_H_

#include <stdint.h>

/* Link timeout: 500 milliseconds */
#define LINK_LOSS_TIMEOUT_MS 500U

/* Results of checking the communication link */
typedef enum
{
    LINK_LOSS_NO_CHANGE = 0,
    LINK_LOSS_DETECTED,
    LINK_LOSS_RECOVERED
} LinkLossResult;

/* Link monitoring state */
typedef struct
{
    uint32_t last_good_message_ms;
    uint32_t loss_count;
    uint8_t is_lost;
} LinkLossState;

/* Initialize link monitoring */
void LinkLoss_Init(
    LinkLossState *state,
    uint32_t current_time_ms
);

/* Call whenever a valid UART message is decoded */
LinkLossResult LinkLoss_OnGoodMessage(
    LinkLossState *state,
    uint32_t current_time_ms
);

/* Check whether the 500 ms timeout has expired */
LinkLossResult LinkLoss_Check(
    LinkLossState *state,
    uint32_t current_time_ms
);

#endif /* LINK_LOSS_H_ */
