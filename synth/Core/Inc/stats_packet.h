#ifndef STATS_PACKET_H
#define STATS_PACKET_H
#include <stdint.h>
#define STATS_FRAME_SIZE 35U
typedef struct {
    uint16_t seq;
    uint32_t last, max;
    uint16_t cpu;
    uint32_t underruns, good;
    uint16_t bad, overruns, losses, dropped;
    uint8_t flags, voices;
} StatsSnapshot;
static inline void stats_put16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8);
}
static inline void stats_put32(uint8_t *p, uint32_t v)
{
    stats_put16(p, (uint16_t)v); stats_put16(p+2, (uint16_t)(v >> 16));
}
static inline void stats_encode(uint8_t *p, const StatsSnapshot *s)
{
    p[0]=0xAA; p[1]=0x55; p[2]=1; p[3]=30;
    stats_put16(p+4,s->seq); stats_put32(p+6,s->last); stats_put32(p+10,s->max);
    stats_put16(p+14,s->cpu); stats_put32(p+16,s->underruns); stats_put32(p+20,s->good);
    stats_put16(p+24,s->bad); stats_put16(p+26,s->overruns); stats_put16(p+28,s->losses);
    stats_put16(p+30,s->dropped); p[32]=s->flags; p[33]=s->voices;
    p[34]=0; for (uint8_t i=4;i<34;i++) { p[34]^=p[i]; }
}
#endif
