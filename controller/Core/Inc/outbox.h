
#ifndef OUTBOX_H_
#define OUTBOX_H_

#include <stdint.h>

/* Maximum number of queued events */
#define OUTBOX_CAPACITY 16U

/* Internal event types */
#define NOTE_OFF        0U
#define NOTE_ON         1U
#define VOLUME_EVENT    2U
#define HEARTBEAT_EVENT 3U

/* Outgoing controller event */
typedef struct
{
    uint8_t button_index;
    uint8_t event_type;
    uint8_t value;
} OutboxEvent;

/* Debugging counter */
extern volatile uint32_t g_outbox_dropped_events;

/* Initialize the event queue */
void Outbox_Init(void);

/* Add a note or heartbeat event */
uint8_t Outbox_PushFromISR(
    uint8_t button_index,
    uint8_t event_type);

/* Add a volume event */
uint8_t Outbox_PushVolumeFromISR(uint8_t volume);

/* Retrieve the next event */
uint8_t Outbox_Pop(OutboxEvent *event);

#endif /* OUTBOX_H_ */
