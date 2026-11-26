#include "audio_test.h"
#include "voices.h"

/* Watch these in Live Expressions. One block = one 48-sample batch = about 1 ms. */
static volatile uint32_t test_stage = 0;
static volatile uint32_t test_blocks = 0;

/* 1: A4 held forever. */
static void test_a4(void)
{
    if (test_blocks == 0) {
        voices_note_on(5);
        test_blocks = 1;
    }
}

/* 2: notes 0-7 in order: on for 900 ms, then a 100 ms gap (50 ms fade-out). */
static void test_notes(void)
{
    if (test_blocks == 0) {
        voices_note_on((uint8_t)test_stage);
    } else if (test_blocks == 900U) {
        voices_note_off((uint8_t)test_stage);
    }
    if (++test_blocks >= 1000U) {
        test_blocks = 0;
        test_stage = (test_stage + 1U) % 8U;
    }
}

/* 3: voice tests, 4,000 blocks (about 4 s) per stage.
   0: chord C4 + E4 + G4 (keys 0, 2, 4)
   1: press key 2 again while held      -> keeps playing, no restart
   2: NoteOn key 7                      -> steals the oldest (key 0)
   3: late NoteOff key 0                -> ignored, key 7 keeps playing
   4: NoteOn key 6 then NoteOff key 6   -> steals key 4, then just goes free
   5: all off                           -> all voices fade out and go free */
static void test_voices(void)
{
    if (test_blocks == 0) {
        switch (test_stage) {
        case 0: voices_note_on(0); voices_note_on(2); voices_note_on(4); break;
        case 1: voices_note_on(2); break;
        case 2: voices_note_on(7); break;
        case 3: voices_note_off(0); break;
        case 4: voices_note_on(6); voices_note_off(6); break;
        default: voices_all_off(); break;
        }
    }
    if (++test_blocks >= 4000U) {
        test_blocks = 0;
        test_stage = (test_stage + 1U) % 6U;
    }
}

/* 4: envelope, 1,000-block cycle on A4 (key 5).
   block 0:   NoteOn             -> 5 ms fade-in
   block 300: NoteOff            -> 50 ms fade-out starts
   block 320: NoteOn again       -> fades in from about 0.6, not from 0
   block 600: NoteOff            -> fades out, voice free by about block 650 */
static void test_envelope(void)
{
    if (test_blocks == 0U || test_blocks == 320U) {
        voices_note_on(5);
    } else if (test_blocks == 300U || test_blocks == 600U) {
        voices_note_off(5);
    }
    if (++test_blocks >= 1000U) {
        test_blocks = 0;
    }
}

/* 5: volume on A4 held, 3,000 blocks (about 3 s) per stage.
   0: volume 255   -> one note swings about 1366..2730
   1: volume 128   -> about 1706..2390
   2: volume 0     -> flat 2048
   3: sweep 0 -> 255, +1 every 10 blocks (about 2.6 s), then stays at 255 */
static void test_volume(void)
{
    if (test_stage == 0U && test_blocks == 0U) {
        voices_note_on(5);
    }
    if (test_blocks == 0U) {
        switch (test_stage) {
        case 0: voices_set_volume(255); break;
        case 1: voices_set_volume(128); break;
        case 2: voices_set_volume(0);   break;
        default: break;
        }
    }
    if (test_stage == 3U && (test_blocks % 10U) == 0U && test_blocks <= 2550U) {
        voices_set_volume((uint8_t)(test_blocks / 10U));
    }
    if (++test_blocks >= 3000U) {
        test_blocks = 0;
        test_stage = (test_stage + 1U) % 4U;
    }
}

void audio_test_tick(void)
{
    switch (AUDIO_TEST_MODE) {
    case 1:  test_a4();       break;
    case 2:  test_notes();    break;
    case 3:  test_voices();   break;
    case 4:  test_envelope(); break;
    default: test_volume();   break;
    }
}
