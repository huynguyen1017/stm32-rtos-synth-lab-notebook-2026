#ifndef STATS_H
#define STATS_H
#include <stdint.h>
extern volatile uint32_t stats_tx_missed;
void stats_send(void);
#endif
