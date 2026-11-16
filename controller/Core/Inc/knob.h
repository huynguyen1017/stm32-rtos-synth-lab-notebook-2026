
#ifndef KNOB_H_
#define KNOB_H_

#include <stdint.h>

/* Read the volume knob every 10 ms */
#define KNOB_SAMPLE_INTERVAL_MS 10U

/* Volume output range: 0 to 255 */
#define KNOB_VOLUME_MAX 255U

/* Minimum change required to send a new volume event */
#define KNOB_THRESHOLD 2U

/* Initialize ADC-based volume monitoring */
void Knob_Init(void);

/* Called every 1 ms by TIM6 */
void Knob_Tick1ms(void);

/* Variables for debugger verification */
extern volatile uint32_t g_volume_event_count;
extern volatile uint16_t g_volume_last_sent;

#endif /* KNOB_H_ */
