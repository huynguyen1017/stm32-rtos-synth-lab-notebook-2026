#include "audio_out.h"
#include "main.h"
#include "sine.h"
#include "voices.h"

extern DAC_HandleTypeDef hdac1;
extern TIM_HandleTypeDef htim6;

/* Two halves of 48 samples. DMA plays this buffer over and over. */
static uint16_t audio_buffer[AUDIO_BUFFER_SAMPLES];

volatile uint32_t audio_half_count = 0;
volatile uint32_t audio_full_count = 0;

/* T07 test script: 4 stages of about 4 s each, then repeat.
   One half = 48 samples = about 1 ms, so 4000 halves = about 4 s.
   stage 0: chord C4 + E4 + G4          (keys 0, 2, 4)
   stage 1: NoteOn C5 (key 7)           -> steals the oldest voice (key 0)
   stage 2: late NoteOff for key 0      -> must change nothing, key 7 keeps playing
   stage 3: NoteOff 2, 4, 7             -> silence (all voices free)       */
#define TEST_BLOCKS_PER_STAGE  4000U

static volatile uint32_t test_stage = 0;
static uint32_t test_blocks = 0;

static void test_script(void)
{
    if (test_blocks == 0) {
        switch (test_stage) {
        case 0:
            voices_all_off();
            voices_note_on(0);
            voices_note_on(2);
            voices_note_on(4);
            break;
        case 1:
            voices_note_on(7);
            break;
        case 2:
            voices_note_off(0);
            break;
        default:
            voices_note_off(2);
            voices_note_off(4);
            voices_note_off(7);
            break;
        }
    }

    if (++test_blocks >= TEST_BLOCKS_PER_STAGE) {
        test_blocks = 0;
        test_stage = (test_stage + 1U) % 4U;
    }
}

/* Fill one half (48 samples) of the buffer. */
static void audio_fill_half(uint16_t *half)
{
    test_script();
    voices_render(half, AUDIO_BLOCK_SAMPLES);
}

void audio_out_start(void)
{
    sine_init();
    voices_init();

    /* Fill both halves before starting so the first output is already valid. */
    audio_fill_half(&audio_buffer[0]);
    audio_fill_half(&audio_buffer[AUDIO_BLOCK_SAMPLES]);

    /* Start the DAC with DMA first, then the timer that triggers it. */
    HAL_DAC_Start_DMA(&hdac1, DAC_CHANNEL_1,
                      (uint32_t *)audio_buffer, AUDIO_BUFFER_SAMPLES,
                      DAC_ALIGN_12B_R);
    HAL_TIM_Base_Start(&htim6);
}

/* First half just finished playing, so refill it while the second half plays. */
void HAL_DAC_ConvHalfCpltCallbackCh1(DAC_HandleTypeDef *hdac)
{
    (void)hdac;
    audio_half_count++;
    audio_fill_half(&audio_buffer[0]);
}

/* Second half just finished playing, so refill it while the first half plays. */
void HAL_DAC_ConvCpltCallbackCh1(DAC_HandleTypeDef *hdac)
{
    (void)hdac;
    audio_full_count++;
    audio_fill_half(&audio_buffer[AUDIO_BLOCK_SAMPLES]);
}
