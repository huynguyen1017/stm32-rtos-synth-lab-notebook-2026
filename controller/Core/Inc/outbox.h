
#ifndef OUTBOX_H_
#define OUTBOX_H_

#include <stdint.h>

#define OUTBOX_CAPACITY 16U

#define NOTE_OFF 0U
#define NOTE_ON  1U
#define VOLUME_EVENT 2U

/* One confirmed piano button event */
typedef struct
{
    uint8_t button_index;
    uint8_t event_type;
    uint8_t value;
} OutboxEvent;

/* Number of events dropped if the queue becomes full */
extern volatile uint32_t g_outbox_dropped_events;

/* Initialize the event queue */
void Outbox_Init(void);

/* Add an event from the timer interrupt */
uint8_t Outbox_PushFromISR(uint8_t button_index,
                           uint8_t event_type);
uint8_t Outbox_PushVolumeFromISR(uint8_t volume);

/* Retrieve the next event for transmission */
uint8_t Outbox_Pop(OutboxEvent *event);

#endif /* OUTBOX_H_ */
