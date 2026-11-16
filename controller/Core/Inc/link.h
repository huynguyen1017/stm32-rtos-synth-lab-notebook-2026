
#ifndef LINK_H_
#define LINK_H_

#include <stdint.h>

/* Initialize the controller UART link */
void Link_Init(void);

/* Start transmitting an event if USART1 is idle */
void Link_TrySend(void);

/* Debugging counters */
extern volatile uint32_t g_link_tx_count;
extern volatile uint32_t g_link_tx_start_errors;
extern volatile uint32_t g_link_unknown_events;

#endif /* LINK_H_ */
