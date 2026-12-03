
#include "link.h"
#include "main.h"
#include "outbox.h"
#include "protocol.h"

/* Opt-in controller-side message sniffing; synth telemetry is independent. */
#include "config.h"

/* UART handles initialized in main.c */
extern UART_HandleTypeDef huart1;

#if MIRROR_TO_PC
extern UART_HandleTypeDef huart2;
#endif

/* Current smoothed volume from knob.c */
extern volatile uint8_t g_volume_smoothed;

/* UART debugging counters */
volatile uint32_t g_link_tx_count = 0U;
volatile uint32_t g_link_tx_start_errors = 0U;
volatile uint32_t g_link_unknown_events = 0U;

/* Flood-test status and counters */
volatile uint8_t g_link_flood_mode = 0U;
volatile uint32_t g_link_flood_tx_count = 0U;

#if MIRROR_TO_PC
volatile uint32_t g_link_pc_mirror_count = 0U;
volatile uint32_t g_link_pc_mirror_errors = 0U;
#endif

/* UART transmission state */
static uint8_t tx_buffer[PROTOCOL_MESSAGE_SIZE];
static volatile uint8_t tx_busy = 0U;
static volatile uint8_t tx_is_filler = 0U;

#if MIRROR_TO_PC
static uint8_t pc_buffer[PROTOCOL_MESSAGE_SIZE];
static volatile uint8_t pc_busy = 0U;
#endif

/* Preserve real events if transmission cannot start */
static OutboxEvent pending_event;
static uint8_t pending_valid = 0U;

/* Initialize UART communication */
void Link_Init(void)
{
    tx_busy = 0U;
    tx_is_filler = 0U;
    pending_valid = 0U;

    g_link_flood_mode = 0U;
    g_link_flood_tx_count = 0U;

    g_link_tx_count = 0U;
    g_link_tx_start_errors = 0U;
    g_link_unknown_events = 0U;

#if MIRROR_TO_PC
    pc_busy = 0U;
    g_link_pc_mirror_count = 0U;
    g_link_pc_mirror_errors = 0U;
#endif
}

/* Enable or disable flood-test mode */
void Link_SetFloodMode(uint8_t enabled)
{
    g_link_flood_mode = (enabled != 0U) ? 1U : 0U;
}

/* Send the next UART message without blocking */
void Link_TrySend(void)
{
    uint8_t type;
    uint8_t value;
    uint8_t is_filler = 0U;

    /* USART1 is currently transmitting */
    if (tx_busy != 0U)
    {
        return;
    }

#if MIRROR_TO_PC
    /*
     * Normal mode waits for PC mirroring.
     * Flood mode must not be slowed down by USART2.
     */
    if ((g_link_flood_mode == 0U) &&
        (pc_busy != 0U))
    {
        return;
    }
#endif

    /*
     * Real events always take priority.
     * Send filler messages only when the outbox is empty.
     */
    if (pending_valid == 0U)
    {
        if (Outbox_Pop(&pending_event) != 0U)
        {
            pending_valid = 1U;
        }
        else if (g_link_flood_mode != 0U)
        {
            is_filler = 1U;
        }
        else
        {
            return;
        }
    }

    if (is_filler != 0U)
    {
        /*
         * Flood the link with the current volume.
         * This does not change the actual volume.
         */
        type = PROTOCOL_VOLUME;
        value = g_volume_smoothed;
    }
    else
    {
        /* Convert a real event into its protocol message */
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
    }

    /* Build the standard four-byte UART message */
    Protocol_BuildMessage(type, value, tx_buffer);

    /* Start USART1 transmission */
    tx_busy = 1U;
    tx_is_filler = is_filler;

    if (HAL_UART_Transmit_IT(&huart1,
                             tx_buffer,
                             PROTOCOL_MESSAGE_SIZE) != HAL_OK)
    {
        tx_busy = 0U;
        tx_is_filler = 0U;
        g_link_tx_start_errors++;

        /* Real events remain pending for retry */
        return;
    }

    /* A real event has now been handed to USART1 */
    if (is_filler == 0U)
    {
        pending_valid = 0U;
    }

#if MIRROR_TO_PC
    /*
     * Mirror messages only during normal operation.
     * Mirroring every flood message would limit throughput.
     */
    if (g_link_flood_mode == 0U)
    {
        for (uint8_t i = 0U;
             i < PROTOCOL_MESSAGE_SIZE;
             i++)
        {
            pc_buffer[i] = tx_buffer[i];
        }

        pc_busy = 1U;

        if (HAL_UART_Transmit_IT(&huart2,
                                 pc_buffer,
                                 PROTOCOL_MESSAGE_SIZE) != HAL_OK)
        {
            pc_busy = 0U;
            g_link_pc_mirror_errors++;
        }
    }
#endif
}

/* Called when a UART transmission finishes */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        g_link_tx_count++;

        if (tx_is_filler != 0U)
        {
            g_link_flood_tx_count++;
        }

        tx_is_filler = 0U;
        tx_busy = 0U;

        /*
         * Immediately start the next message.
         * In flood mode, this keeps USART1 busy.
         */
        Link_TrySend();
    }

#if MIRROR_TO_PC
    else if (huart->Instance == USART2)
    {
        g_link_pc_mirror_count++;
        pc_busy = 0U;
    }
#endif
}
