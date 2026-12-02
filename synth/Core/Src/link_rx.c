
#include "link_rx.h"

#include <stddef.h>

/*
 * Validate a complete four-byte UART message.
 */
static uint8_t LinkRx_IsValidMessage(const uint8_t *message)
{
    uint8_t type = message[1];
    uint8_t value = message[2];

    if (message[0] != PROTOCOL_START)
    {
        return 0U;
    }

    if (message[3] != Protocol_Checksum(type, value))
    {
        return 0U;
    }

    switch (type)
    {
        case PROTOCOL_NOTE_ON:
        case PROTOCOL_NOTE_OFF:
            /* Eight notes: indices 0 through 7 */
            return (value <= 7U) ? 1U : 0U;

        case PROTOCOL_VOLUME:
            /* Volume accepts every 8-bit value */
            return 1U;

        case PROTOCOL_HEARTBEAT:
            /* Heartbeat payload must be zero */
            return (value == 0U) ? 1U : 0U;

        default:
            return 0U;
    }
}

/*
 * Initialize decoder state and counters.
 */
void LinkRx_Init(LinkRxDecoder *decoder)
{
    if (decoder == NULL)
    {
        return;
    }

    for (uint8_t i = 0U; i < PROTOCOL_MESSAGE_SIZE; i++)
    {
        decoder->buffer[i] = 0U;
    }

    decoder->length = 0U;
    decoder->good_messages = 0U;
    decoder->bad_messages = 0U;
}

/*
 * Process one incoming UART byte.
 *
 * Returns 1 only when a valid message is decoded.
 */
uint8_t LinkRx_ProcessByte(
    LinkRxDecoder *decoder,
    uint8_t byte,
    LinkRxEvent *event)
{
    if ((decoder == NULL) || (event == NULL))
    {
        return 0U;
    }

    /*
     * Wait for the start marker.
     */
    if (decoder->length == 0U)
    {
        if (byte != PROTOCOL_START)
        {
            return 0U;
        }

        decoder->buffer[0] = byte;
        decoder->length = 1U;
        return 0U;
    }

    /*
     * Collect the remaining message bytes.
     */
    decoder->buffer[decoder->length] = byte;
    decoder->length++;

    if (decoder->length < PROTOCOL_MESSAGE_SIZE)
    {
        return 0U;
    }

    /*
     * A complete message has been collected.
     */
    if (LinkRx_IsValidMessage(decoder->buffer) != 0U)
    {
        event->type = decoder->buffer[1];
        event->value = decoder->buffer[2];

        decoder->good_messages++;
        decoder->length = 0U;

        return 1U;
    }

    /*
     * Invalid message: count the failure.
     */
    decoder->bad_messages++;

    /*
     * Resynchronize without discarding all four bytes.
     *
     * Drop the first byte and search the remaining
     * three bytes for the next start marker.
     *
     * This preserves potential message beginnings.
     */
    for (uint8_t start = 1U;
         start < PROTOCOL_MESSAGE_SIZE;
         start++)
    {
        if (decoder->buffer[start] == PROTOCOL_START)
        {
            uint8_t remaining =
                (uint8_t)(PROTOCOL_MESSAGE_SIZE - start);

            for (uint8_t i = 0U; i < remaining; i++)
            {
                decoder->buffer[i] =
                    decoder->buffer[start + i];
            }

            decoder->length = remaining;
            return 0U;
        }
    }

    /*
     * No start marker remains.
     * Wait for a new message.
     */
    decoder->length = 0U;

    return 0U;
}
