#include <stdio.h>
#include "stats_packet.h"
int main(void) {
    StatsSnapshot s = {65535, 31902, 40000, 277, 3, 2880, 2, 1, 4, 5, 6, 3};
    uint8_t p[STATS_FRAME_SIZE];
    stats_encode(p, &s);
    return fwrite(p,1,sizeof p,stdout) == sizeof p ? 0 : 1;
}
