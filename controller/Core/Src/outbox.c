
#include "outbox.h"
#include "main.h"

/* Circular event queue */
static OutboxEvent event_buffer[OUTBOX_CAPACITY];

static volatile uint8_t write_index = 0U;
static volatile uint8_t read_index = 0U;
static volatile uint8_t event_count = 0U;

/* Number of events lost when the queue is full */
volatile uint32_t g_outbox_dropped_events = 0U;

/* Initialize the event queue */
void Outbox_Init(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    write_index = 0U;
    read_index = 0U;
    event_count = 0U;
    g_outbox_dropped_events = 0U;

    __set_PRIMASK(primask);
}

/* Internal function to queue any type of event */
static uint8_t Outbox_PushEventFromISR(
    uint8_t button_index,
    uint8_t event_type,
    uint8_t value)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    if (event_count >= OUTBOX_CAPACITY)
    {
        g_outbox_dropped_events++;
        __set_PRIMASK(primask);
        return 0U;
    }

    event_buffer[write_index].button_index = button_index;
    event_buffer[write_index].event_type = event_type;
    event_buffer[write_index].value = value;

    write_index++;

    if (write_index >= OUTBOX_CAPACITY)
    {
        write_index = 0U;
    }

    event_count++;

    __set_PRIMASK(primask);
    return 1U;
}

/* Queue a NoteOn or NoteOff event */
uint8_t Outbox_PushFromISR(
    uint8_t button_index,
    uint8_t event_type)
{
    return Outbox_PushEventFromISR(
        button_index,
        event_type,
        0U);
}

/* Queue a volume change */
uint8_t Outbox_PushVolumeFromISR(uint8_t volume)
{
    return Outbox_PushEventFromISR(
        0U,
        VOLUME_EVENT,
        volume);
}

/* Retrieve the oldest queued event */
uint8_t Outbox_Pop(OutboxEvent *event)
{
    if (event == 0)
    {
        return 0U;
    }

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    if (event_count == 0U)
    {
        __set_PRIMASK(primask);
        return 0U;
    }

    *event = event_buffer[read_index];

    read_index++;

    if (read_index >= OUTBOX_CAPACITY)
    {
        read_index = 0U;
    }

    event_count--;

    __set_PRIMASK(primask);
    return 1U;
}

