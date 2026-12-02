#ifndef EVENTS_H
#define EVENTS_H

#include <stdint.h>
#include "protocol.h"

/* Internal-only event sent by LinkTask on 500 ms link loss (T27).
   Never transmitted on the wire; chosen above all wire protocol types. */
#define EVENT_ALL_OFF 0x80U

/* Event passed from LinkTask to AudioTask through the FreeRTOS queue.
   `type` uses PROTOCOL_NOTE_ON / PROTOCOL_NOTE_OFF / PROTOCOL_VOLUME
   from common/protocol.h, or EVENT_ALL_OFF. */
typedef struct {
    uint8_t type;
    uint8_t value;
} synth_event_t;

#endif /* EVENTS_H */
