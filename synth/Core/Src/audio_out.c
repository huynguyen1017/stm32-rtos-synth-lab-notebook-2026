#include "audio_out.h"
#include "main.h"
#include "sine.h"
#include "notes.h"

extern DAC_HandleTypeDef hdac1;
extern TIM_HandleTypeDef htim6;

/* Two halves of 48 samples. DMA plays this buffer over and over. */
static uint16_t audio_buffer[AUDIO_BUFFER_SAMPLES];

/* T06 test voice: plays notes 0-7 in order, 1 second each, on repeat.
   One half = 48 samples = about 1.0002 ms, so 1000 halves = about 1 s. */
#define TEST_BLOCKS_PER_NOTE  1000U

static uint32_t test_phase = 0;
static volatile uint32_t test_note = 0;   /* 0-7, same numbering as the controller */
static uint32_t test_blocks = 0;

volatile uint32_t audio_half_count = 0;
volatile uint32_t audio_full_count = 0;

/* Fill one half (48 samples) of the buffer. Output = 2048 + sine/3. */
static void audio_fill_half(uint16_t *half)
{
    uint32_t step = note_step[test_note];

    for (uint32_t i = 0; i < AUDIO_BLOCK_SAMPLES; i++) {
        int16_t s = sine_next(&test_phase, step);
        half[i] = (uint16_t)(2048 + s / 3);
    }

    /* After 1 second, move to the next note. */
    if (++test_blocks >= TEST_BLOCKS_PER_NOTE) {
        test_blocks = 0;
        test_note = (test_note + 1U) % NOTE_COUNT;
    }
}

void audio_out_start(void)
{
    sine_init();

    /* Fill both halves before starting so the first output is already a sine. */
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
