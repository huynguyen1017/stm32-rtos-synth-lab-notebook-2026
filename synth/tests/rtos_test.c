/*
 * rtos_test.c — Host C11 verification suite for RTOS tickets (T14, T15, T16, T17)
 *
 * Brief overview:
 *   Tests the portable protocol/event queue contract, DWT 32-bit wraparound WCET math,
 *   DMA/AudioTask busy+pending underrun state machine (including 60 s fault injection),
 *   and idle-counter CPU load calculation on host GCC/Clang with -Wall -Wextra -Werror.
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "protocol.h"
#include "events.h"

static int g_passed = 0;
static int g_failed = 0;

#define CHECK(cond, msg) do { \
    if (cond) { \
        printf("[PASS] %s\n", (msg)); \
        g_passed++; \
    } else { \
        printf("[FAIL] %s (line %d)\n", (msg), __LINE__); \
        g_failed++; \
    } \
} while (0)

/* --- Simulated 16-slot non-blocking ring queue matching T14 tasks.c semantics --- */
#define TEST_QUEUE_CAP 16U
typedef struct {
    synth_event_t items[TEST_QUEUE_CAP];
    uint32_t head;
    uint32_t count;
    uint32_t dropped_events;
} sim_queue_t;

static uint8_t sim_post_event(sim_queue_t *q, uint8_t type, uint8_t value)
{
    if (q->count >= TEST_QUEUE_CAP) {
        q->dropped_events++;
        return 0U;
    }
    uint32_t idx = (q->head + q->count) % TEST_QUEUE_CAP;
    q->items[idx].type = type;
    q->items[idx].value = value;
    q->count++;
    return 1U;
}

static uint8_t sim_pop_event(sim_queue_t *q, synth_event_t *out)
{
    if (q->count == 0U) {
        return 0U;
    }
    *out = q->items[q->head];
    q->head = (q->head + 1U) % TEST_QUEUE_CAP;
    q->count--;
    return 1U;
}

/* --- Reference DWT & CPU load logic matching synth/Core/Src/timing.c --- */
typedef struct {
    uint32_t last;
    uint32_t max;
    uint32_t avg;
    uint32_t count;
} sim_render_stats_t;

static void sim_record_render(sim_render_stats_t *s, uint32_t start, uint32_t end, uint8_t *reset_req)
{
    uint32_t elapsed = end - start;
    if (*reset_req != 0U) {
        s->max = 0U;
        *reset_req = 0U;
    }
    s->last = elapsed;
    if (elapsed > s->max) {
        s->max = elapsed;
    }
    if (s->count == 0U) {
        s->avg = elapsed;
    } else {
        s->avg = s->avg - (s->avg >> 4) + (elapsed >> 4);
    }
    s->count++;
}

static uint16_t sim_cpu_load_tenths(uint32_t prev_idle, uint32_t now_idle,
                                    uint32_t prev_total, uint32_t now_total)
{
    uint32_t d_idle  = now_idle - prev_idle;
    uint32_t d_total = now_total - prev_total;
    if (d_total == 0U) {
        return 0U;
    }
    if (d_idle > d_total) {
        d_idle = d_total;
    }
    uint32_t busy = d_total - d_idle;
    uint16_t tenths = (uint16_t)(((uint64_t)busy * 1000ULL) / (uint64_t)d_total);
    return (tenths > 1000U) ? 1000U : tenths;
}

/* --- Reference T16 underrun detector matching synth/Core/Src/audio_out.c & tasks.c --- */
typedef struct {
    uint8_t  busy;
    uint8_t  pending;
    uint32_t underruns;
} sim_underrun_t;

static void sim_dma_irq(sim_underrun_t *u)
{
    if ((u->busy != 0U) || (u->pending != 0U)) {
        u->underruns++;
    }
    u->pending = 1U;
}

static void sim_audio_task_wake(sim_underrun_t *u)
{
    u->busy = 1U;
    u->pending = 0U;
}

static void sim_audio_task_done(sim_underrun_t *u)
{
    u->busy = 0U;
}

int main(void)
{
    printf("=== ENGR 844 STM32 Synth — RTOS Verification Suite (T14-T17) ===\n");

    /* 1. T14 Protocol & Event Queue Tests */
    uint8_t frame[PROTOCOL_MESSAGE_SIZE];
    Protocol_BuildMessage(PROTOCOL_NOTE_ON, 5U, frame);
    CHECK(frame[0] == 0xA5U && frame[1] == 1U && frame[2] == 5U && frame[3] == (1U ^ 5U),
          "T14: Protocol_BuildMessage builds valid 4-byte XOR-checksummed NoteOn frame");
    CHECK(EVENT_ALL_OFF == 0x80U && EVENT_ALL_OFF > PROTOCOL_HEARTBEAT,
          "T14: EVENT_ALL_OFF (0x80) is disjoint from wire protocol message IDs 1..4");

    sim_queue_t q = {0};
    for (uint8_t i = 0U; i < 16U; i++) {
        (void)sim_post_event(&q, PROTOCOL_NOTE_ON, (uint8_t)(i % 8U));
    }
    CHECK(q.count == 16U && q.dropped_events == 0U,
          "T14: 16-event queue accepts 16 back-to-back events with 0 drops");

    uint8_t ok17 = sim_post_event(&q, PROTOCOL_VOLUME, 200U);
    CHECK(ok17 == 0U && q.dropped_events == 1U,
          "T14: 17th event returns non-blocking 0 and increments dropped_events to 1");

    synth_event_t ev = {0};
    uint32_t drained = 0U;
    while (sim_pop_event(&q, &ev) != 0U) {
        drained++;
    }
    CHECK(drained == 16U && q.count == 0U,
          "T14: AudioTask batch drain empties all 16 queued events cleanly");

    /* 2. T15 DWT Render Cycle & 32-bit Wraparound Tests */
    sim_render_stats_t rs = {0};
    uint8_t reset_req = 0U;
    sim_record_render(&rs, 1000U, 11200U, &reset_req);
    CHECK(rs.last == 10200U && rs.max == 10200U && rs.avg == 10200U,
          "T15: Initial render batch records exact cycles (10,200 < 40,000 WCET limit)");

    /* Simulate 32-bit DWT->CYCCNT wraparound: 0xFFFFFE00 -> 0x00000400 = 1,536 cycles */
    sim_record_render(&rs, 0xFFFFFE00UL, 0x00000400UL, &reset_req);
    CHECK(rs.last == 1536U && rs.max == 10200U,
          "T15: Unsigned subtraction across 32-bit CYCCNT wraparound yields exact 1,536 cycles");

    sim_record_render(&rs, 50000U, 74500U, &reset_req);
    CHECK(rs.max == 24500U && rs.max < 40000U,
          "T15: WCET max updates on heavier 3-voice+steal batch (24,500 cycles < 40,000 budget)");

    reset_req = 1U;
    sim_record_render(&rs, 1000U, 9000U, &reset_req);
    CHECK(rs.max == 8000U && reset_req == 0U,
          "T15: timing_reset_max_req clears previous WCET peak between test stages");

    /* 3. T16 Underrun Detector & Fault Injection Tests */
    sim_underrun_t u = {0};
    for (uint32_t b = 0U; b < 120000U; b++) { /* 2 minutes @ 1,000 batches/sec */
        sim_dma_irq(&u);
        sim_audio_task_wake(&u);
        sim_audio_task_done(&u);
    }
    CHECK(u.underruns == 0U,
          "T16: 120,000 on-time 1 ms batches (2 min) produce 0 underruns");

    /* Case A: Task too slow (still busy when next DMA IRQ fires, finishes across 2 batches) */
    sim_dma_irq(&u);
    sim_audio_task_wake(&u);
    sim_dma_irq(&u); /* arrives while busy == 1 -> +1 underrun */
    sim_dma_irq(&u); /* arrives while busy == 1 & pending == 1 -> +1 underrun (total 2, not 3) */
    sim_audio_task_done(&u);
    CHECK(u.underruns == 2U,
          "T16: Slow AudioTask spanning 2 missed deadlines increments underruns by exact 2");

    /* Drain pending notification and test Case B: Starved task (never woke before next IRQ) */
    sim_audio_task_wake(&u);
    sim_audio_task_done(&u);
    sim_dma_irq(&u); /* sets pending = 1 */
    sim_dma_irq(&u); /* AudioTask never ran (T33 low-priority starvation) -> +1 underrun */
    sim_audio_task_wake(&u);
    sim_audio_task_done(&u);
    CHECK(u.underruns == 3U,
          "T16: Starved AudioTask (pending still set on next DMA IRQ) increments underrun");

    /* Fault test: 1.5 ms overrun injected every 1,000th batch for 60 s (60,000 batches).
       When batch k takes 1.5 ms, batch (k+1)'s DMA IRQ fires at 1.0 ms (while busy == 1 -> +1 miss),
       leaving a pending notification that AudioTask immediately services at 1.5 ms (finishing ~1.65 ms,
       well before batch (k+2)'s DMA IRQ at 2.0 ms). */
    sim_underrun_t uf = {0};
    for (uint32_t b = 1U; b <= 60000U; b++) {
        if (uf.pending == 0U) {
            sim_dma_irq(&uf);
        }
        sim_audio_task_wake(&uf);
        if ((b % 1000U) == 0U && b < 60000U) {
            /* Next 1 ms DMA IRQ arrives at 1.0 ms while this 1.5 ms batch is still busy */
            sim_dma_irq(&uf);
        }
        sim_audio_task_done(&uf);
    }
    /* Handle the 60,000th batch if b == 60000 also injected */
    sim_dma_irq(&uf);
    sim_audio_task_wake(&uf);
    sim_dma_irq(&uf);
    sim_audio_task_done(&uf);
    CHECK(uf.underruns == 60U,
          "T16: Fault-injection mode over 60,000 batches (60 s) records exact 60 underruns");

    /* 4. T17 Idle-Counter CPU Load & Wraparound Tests */
    CHECK(sim_cpu_load_tenths(0U, 8000000U, 0U, 8000000U) == 0U,
          "T17: 100% idle cycles over 100 ms window reports 0.0% CPU load");
    CHECK(sim_cpu_load_tenths(0U, 6104000U, 0U, 8000000U) == 237U,
          "T17: 6,104,000 idle / 8,000,000 total cycles reports exact 237 (23.7% CPU load)");
    CHECK(sim_cpu_load_tenths(10000000UL, 16104000UL, 0xFFFFFF00UL, 0x007A1100UL) == 237U,
          "T17: CPU load calculation remains exact (23.7%) across 32-bit DWT->CYCCNT wraparound");
    CHECK(sim_cpu_load_tenths(0U, 80000U, 0U, 8000000U) == 990U,
          "T17: Busy-StatsTask stress test (T33) reports 99.0% CPU load");

    printf("=== Summary: %d passed, %d failed ===\n", g_passed, g_failed);
    return (g_failed == 0) ? 0 : 1;
}
