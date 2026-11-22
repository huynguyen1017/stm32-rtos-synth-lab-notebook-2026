
#ifndef LINK_RX_H_
#define LINK_RX_H_

#include <stdint.h>
#include "protocol.h"

/* A successfully decoded UART message */
typedef struct
{
    uint8_t type;
    uint8_t value;
} LinkRxEvent;

/* Decoder state and diagnostic counters */
typedef struct
{
    uint8_t buffer[PROTOCOL_MESSAGE_SIZE];
    uint8_t length;

    uint32_t good_messages;
    uint32_t bad_messages;
} LinkRxDecoder;

/* Initialize or reset the decoder */
void LinkRx_Init(LinkRxDecoder *decoder);

/*
 * Feed one received byte into the decoder.
 *
 * Returns:
 *   1 = a complete, valid message was decoded
 *   0 = no valid message is ready
 *
 * When the return value is 1, event contains
 * the decoded message type and value.
 */
uint8_t LinkRx_ProcessByte(
    LinkRxDecoder *decoder,
    uint8_t byte,
    LinkRxEvent *event
);

#endif /* LINK_RX_H_ */
