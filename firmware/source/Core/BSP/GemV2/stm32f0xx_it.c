// This is the stock standard STM interrupt file full of handlers
#include "stm32f0xx_it.h"
#include "Pins.h"
#include "Setup.h"
#include "cmsis_os.h"
#include "stm32f0xx.h"
#include "stm32f0xx_hal.h"

extern TIM_HandleTypeDef htimTick; // HAL time base (stm32f0xx_hal_timebase_TIM.c)

/******************************************************************************/
/*            Cortex-M0 Processor Interruption and Exception Handlers         */
/******************************************************************************/

// Systick is used by FreeRTOS tick
void SysTick_Handler(void) { osSystickHandler(); }

/******************************************************************************/
/* STM32F0xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file.                                          */
/******************************************************************************/

// DMA used to move the ADC readings into system ram
void DMA1_Channel1_IRQHandler(void) { HAL_DMA_IRQHandler(&hdma_adc1); }

// The F072 has a single ADC; its interrupt is shared with the comparators
void ADC1_COMP_IRQHandler(void) { HAL_ADC_IRQHandler(&hadc1); }

// HAL time base
void TIM7_IRQHandler(void) { HAL_TIM_IRQHandler(&htimTick); }

// The tip PWM and ADC control timers are selected in Pins.h
// (TIP_CONTROL_TIMER / ADC_CONTROL_TIMER), so dispatch on the instance.
static void tipOrAdcTimerIRQ(TIM_TypeDef *instance) {
  TIM_HandleTypeDef *handle = &htimADC;
  if (htimTip.Instance == instance) {
    handle = &htimTip;
  }
  HAL_TIM_IRQHandler(handle);
}

void TIM2_IRQHandler(void) { tipOrAdcTimerIRQ(TIM2); }
void TIM3_IRQHandler(void) { tipOrAdcTimerIRQ(TIM3); }

void EXTI4_15_IRQHandler(void) {
#ifdef INT_PD_Pin
  HAL_GPIO_EXTI_IRQHandler(INT_PD_Pin);
#endif
}
