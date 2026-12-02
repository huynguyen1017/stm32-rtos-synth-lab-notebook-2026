# Synthesizer Board Interrupt Priority Map (T12)

- **MCU:** STM32L476RGT6 (Cortex-M4F, 4 priority bits → priorities `0..15`, lower number = higher urgency)
- **NVIC Priority Group:** `NVIC_PRIORITYGROUP_4` (4 bits preemption, 0 bits subpriority)
- **FreeRTOS Rule:** `configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY = 5`. Any ISR calling a FreeRTOS `...FromISR` API **must** have numerical priority `>= 5`.

## Interrupt Priority Table

| Interrupt | IRQ Handler | Preempt Priority | Uses FreeRTOS `FromISR`? | Rationale |
|---|---|---:|---|---|
| DAC1 DMA1 Channel 3 (half/full) | `DMA1_Channel3_IRQHandler` | **5** | Yes (`vTaskNotifyGiveFromISR`) | Most urgent allowed: wakes `AudioTask` for the 1.0002 ms audio deadline |
| USART1 (board link RX) | `USART1_IRQHandler` | **6** | Yes | Controller note/volume bytes must not be dropped |
| USART2 (PC monitor link) | `USART2_IRQHandler` | **7** | Yes (`TxCplt` notification) | PC telemetry monitor only; non-real-time |
| USART2 TX DMA1 Channel 7 | `DMA1_Channel7_IRQHandler` | **7** | Yes (`HAL_UART_TxCpltCallback`) | Companion DMA for USART2 stats TX |
| EXTI Line 15..10 (B1 `PC13`) | `EXTI15_10_IRQHandler` | **7** | Yes | Demo mode / link-speed button; not time-critical |
| TIM7 (HAL timebase, 1 kHz) | `TIM7_IRQHandler` | **15** | No (`HAL_IncTick`) | HAL delay/timeout tick only; does not call FreeRTOS |
| SysTick / PendSV | FreeRTOS port | **15** | Kernel internal | Lowest priority (`configLIBRARY_LOWEST_INTERRUPT_PRIORITY`) |

## Safety Verification (`configASSERT` Test)
1. Ensure `configASSERT(x)` is enabled in `synth/Core/Inc/FreeRTOSConfig.h`.
2. Temporarily change `DMA1_Channel3_IRQn` priority from `5` to `2` (in `MX_DMA_Init()` or `.ioc`), rebuild, and debug in STM32CubeIDE.
3. On the first DMA callback calling `vTaskNotifyGiveFromISR` (starting in T13), FreeRTOS `vPortValidateInterruptPriority()` traps on `configASSERT( ucCurrentPriority >= ucMaxSysCallPriority )`.
4. Restore `DMA1_Channel3_IRQn` priority to `5` and confirm normal audio + LED blink.

- **Hardware Assert Verification Status:** _Pending NUCLEO-L476RG debugger session_
