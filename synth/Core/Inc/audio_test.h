#ifndef AUDIO_TEST_H
#define AUDIO_TEST_H

/* Pick a test, then rebuild and flash:
   1 = A4 held forever                                    (T03)
   2 = 8 notes C4..C5, 1 s each                           (T06)
   3 = chord, re-press, steal, late NoteOff,
       cancelled steal, all off (4 s per stage)           (T07)
   4 = envelope: A4 on 300 ms, off, re-press during
       the fade-out, off (1 s cycle)                      (T08)
   5 = volume on A4: 255, 128, 0, then a slow sweep
       0 -> 255 (3 s per stage)                           (T09) */
#ifndef AUDIO_TEST_MODE
#define AUDIO_TEST_MODE  0
#endif

/* Call once per 48-sample batch, before voices_render(). */
void audio_test_tick(void);

#endif /* AUDIO_TEST_H */
