
#ifndef LINK_H_
#define LINK_H_

#include <stdint.h>

/* Initialize controller UART communication */
void Link_Init(void);

/* Start sending the next message if USART1 is available */
void Link_TrySend(void);

/* Enable or disable UART flood-test mode */
void Link_SetFloodMode(uint8_t enabled);

/* Flood-test status */
extern volatile uint8_t g_link_flood_mode;

/* Number of successfully transmitted filler messages */
extern volatile uint32_t g_link_flood_tx_count;

/* Existing UART debugging counters */
extern volatile uint32_t g_link_tx_count;
extern volatile uint32_t g_link_tx_start_errors;
extern volatile uint32_t g_link_unknown_events;

#endif /* LINK_H_ */
