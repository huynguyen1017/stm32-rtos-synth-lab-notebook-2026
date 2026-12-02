#ifndef PROTOCOL_H_
#define PROTOCOL_H_

#include <stdint.h>

/* Start marker for every UART message */
#define PROTOCOL_START 0xA5U

/* UART message types
 * Note: types 5 (waveform) and 6 (tremolo) are reserved for future extensions.
 */
#define PROTOCOL_NOTE_ON   1U
#define PROTOCOL_NOTE_OFF  2U
#define PROTOCOL_VOLUME    3U
#define PROTOCOL_HEARTBEAT 4U

/* Every message contains exactly 4 bytes: [START, TYPE, VALUE, CHECKSUM] */
#define PROTOCOL_MESSAGE_SIZE 4U

/* Calculate checksum using XOR */
static inline uint8_t Protocol_Checksum(uint8_t type, uint8_t value)
{
    return (uint8_t)(type ^ value);
}

/* Build a complete 4-byte UART message */
static inline void Protocol_BuildMessage(
    uint8_t type,
    uint8_t value,
    uint8_t message[PROTOCOL_MESSAGE_SIZE])
{
    message[0] = PROTOCOL_START;
    message[1] = type;
    message[2] = value;
    message[3] = Protocol_Checksum(type, value);
}

#endif /* PROTOCOL_H_ */
