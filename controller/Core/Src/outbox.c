
#include "outbox.h"
#include "main.h"

/* Circular buffer for 16 outgoing button events */
static OutboxEvent event_buffer[OUTBOX_CAPACITY];

static volatile uint8_t write_index = 0U;
static volatile uint8_t read_index = 0U;
static volatile uint8_t event_count = 0U;

/* Count events lost when the buffer is full */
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

/* Add an event from the timer interrupt */
uint8_t Outbox_PushFromISR(uint8_t button_index,
                           uint8_t event_type)
{
    if (event_count >= OUTBOX_CAPACITY)
    {
        g_outbox_dropped_events++;
        return 0U;
    }

    event_buffer[write_index].button_index = button_index;
    event_buffer[write_index].event_type = event_type;
    event_buffer[write_index].value = 0U;

    write_index++;
    if (write_index >= OUTBOX_CAPACITY)
    {
        write_index = 0U;
    }

    event_count++;

    return 1U;
}

/* Retrieve the oldest event from the main program */
uint8_t Outbox_Pop(OutboxEvent *event)
{
    if (event == NULL)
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

uint8_t Outbox_PushVolumeFromISR(uint8_t volume)
{
    if (event_count >= OUTBOX_CAPACITY)
    {
        g_outbox_dropped_events++;
        return 0U;
    }

    event_buffer[write_index].button_index = 0U;
    event_buffer[write_index].event_type = VOLUME_EVENT;
    event_buffer[write_index].value = volume;

    write_index++;

    if (write_index >= OUTBOX_CAPACITY)
    {
        write_index = 0U;
    }

    event_count++;

    return 1U;
}

