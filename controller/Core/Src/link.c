
#include "link.h"
#include "main.h"
#include "outbox.h"
#include "protocol.h"

/* Set to 1 for PC monitoring, 0 for normal operation */
#define MIRROR_TO_PC 1U

/* UART handles initialized in main.c */
extern UART_HandleTypeDef huart1;

#if MIRROR_TO_PC
extern UART_HandleTypeDef huart2;
#endif

/* Debugging counters */
volatile uint32_t g_link_tx_count = 0U;
volatile uint32_t g_link_tx_start_errors = 0U;
volatile uint32_t g_link_unknown_events = 0U;

#if MIRROR_TO_PC
volatile uint32_t g_link_pc_mirror_count = 0U;
volatile uint32_t g_link_pc_mirror_errors = 0U;
#endif

/* UART transmission state */
static uint8_t tx_buffer[PROTOCOL_MESSAGE_SIZE];
static volatile uint8_t tx_busy = 0U;

#if MIRROR_TO_PC
static uint8_t pc_buffer[PROTOCOL_MESSAGE_SIZE];
static volatile uint8_t pc_busy = 0U;
#endif

/* Preserve an event if transmission cannot start */
static OutboxEvent pending_event;
static uint8_t pending_valid = 0U;

void Link_Init(void)
{
    tx_busy = 0U;
    pending_valid = 0U;

    g_link_tx_count = 0U;
    g_link_tx_start_errors = 0U;
    g_link_unknown_events = 0U;

#if MIRROR_TO_PC
    pc_busy = 0U;
    g_link_pc_mirror_count = 0U;
    g_link_pc_mirror_errors = 0U;
#endif
}

/* Start transmitting when UART is available */
void Link_TrySend(void)
{
    uint8_t type;
    uint8_t value;

    if (tx_busy != 0U)
    {
        return;
    }

#if MIRROR_TO_PC
    if (pc_busy != 0U)
    {
        return;
    }
#endif

    /* Retrieve the next queued event */
    if (pending_valid == 0U)
    {
        if (Outbox_Pop(&pending_event) == 0U)
        {
            return;
        }

        pending_valid = 1U;
    }

    /* Convert event to protocol type and value */
    switch (pending_event.event_type)
    {
        case NOTE_ON:
            type = PROTOCOL_NOTE_ON;
            value = pending_event.button_index;
            break;

        case NOTE_OFF:
            type = PROTOCOL_NOTE_OFF;
            value = pending_event.button_index;
            break;

        case VOLUME_EVENT:
            type = PROTOCOL_VOLUME;
            value = pending_event.value;
            break;

        case HEARTBEAT_EVENT:
            type = PROTOCOL_HEARTBEAT;
            value = 0U;
            break;

        default:
            g_link_unknown_events++;
            pending_valid = 0U;
            return;
    }

    /* Build the four-byte message */
    Protocol_BuildMessage(type, value, tx_buffer);

    /* Send through USART1 to the synthesizer */
    tx_busy = 1U;

    if (HAL_UART_Transmit_IT(&huart1,
                             tx_buffer,
                             PROTOCOL_MESSAGE_SIZE) != HAL_OK)
    {
        tx_busy = 0U;
        g_link_tx_start_errors++;
        return;
    }

    pending_valid = 0U;

#if MIRROR_TO_PC
    /* Copy the same message for PC monitoring */
    for (uint8_t i = 0U; i < PROTOCOL_MESSAGE_SIZE; i++)
    {
        pc_buffer[i] = tx_buffer[i];
    }

    /* Send through USART2 to the laptop */
    pc_busy = 1U;

    if (HAL_UART_Transmit_IT(&huart2,
                             pc_buffer,
                             PROTOCOL_MESSAGE_SIZE) != HAL_OK)
    {
        pc_busy = 0U;
        g_link_pc_mirror_errors++;
    }
#endif
}

/* Called when UART transmission is complete */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        g_link_tx_count++;
        tx_busy = 0U;

        /* Continue sending queued controller events */
        Link_TrySend();
    }

#if MIRROR_TO_PC
    else if (huart->Instance == USART2)
    {
        g_link_pc_mirror_count++;
        pc_busy = 0U;

        /* TIM6 will schedule the next queued event */
    }
#endif
}
