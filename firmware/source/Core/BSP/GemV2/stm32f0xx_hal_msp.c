#include "Pins.h"
#include "Setup.h"
#include "stm32f0xx_hal.h"

/*
 * NVIC priorities: the Cortex-M0 only implements 2 priority bits (0 = highest,
 * 3 = lowest). PendSV and SysTick must stay at the lowest level for FreeRTOS.
 */

/**
 * Initializes the Global MSP.
 */
void HAL_MspInit(void) {
  // SYSCFG replaces the F1 AFIO block (EXTI line mapping, memory remap)
  __HAL_RCC_SYSCFG_CLK_ENABLE();
  __HAL_RCC_PWR_CLK_ENABLE();

  /* System interrupt init*/
  /* SVCall_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(SVCall_IRQn, 0, 0);
  /* PendSV_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(PendSV_IRQn, 3, 0);
  /* SysTick_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(SysTick_IRQn, 3, 0);
}

static void initAnalogPin(GPIO_TypeDef *port, uint16_t pin) {
  GPIO_InitTypeDef GPIO_InitStruct;
  GPIO_InitStruct.Pin       = pin;
  GPIO_InitStruct.Mode      = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull      = GPIO_NOPULL;
  GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Alternate = 0;
  HAL_GPIO_Init(port, &GPIO_InitStruct);
}

void HAL_ADC_MspInit(ADC_HandleTypeDef *hadc) {
  if (hadc->Instance != ADC1) {
    return;
  }
  // The F072 has a single ADC, so every analog input is sampled by ADC1
  __HAL_RCC_ADC1_CLK_ENABLE();

  initAnalogPin(TIP_TEMP_GPIO_Port, TIP_TEMP_Pin);
  initAnalogPin(TMP36_INPUT_GPIO_Port, TMP36_INPUT_Pin);
  initAnalogPin(VIN_GPIO_Port, VIN_Pin);
#ifdef CURRENT_SENSE_Pin
  initAnalogPin(CURRENT_SENSE_GPIO_Port, CURRENT_SENSE_Pin);
#endif
#ifdef PD_VIN_Pin
  initAnalogPin(PD_VIN_GPIO_Port, PD_VIN_Pin);
#endif

  /* ADC1 DMA Init: DMA1 channel 1 is the default ADC request on the F072 */
  hdma_adc1.Instance                 = DMA1_Channel1;
  hdma_adc1.Init.Direction           = DMA_PERIPH_TO_MEMORY;
  hdma_adc1.Init.PeriphInc           = DMA_PINC_DISABLE;
  hdma_adc1.Init.MemInc              = DMA_MINC_ENABLE;
  hdma_adc1.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
  hdma_adc1.Init.MemDataAlignment    = DMA_MDATAALIGN_HALFWORD;
  hdma_adc1.Init.Mode                = DMA_CIRCULAR;
  hdma_adc1.Init.Priority            = DMA_PRIORITY_MEDIUM;
  HAL_DMA_Init(&hdma_adc1);

  __HAL_LINKDMA(hadc, DMA_Handle, hdma_adc1);

  /* ADC1 interrupt Init (shared with the comparators) */
  HAL_NVIC_SetPriority(ADC1_COMP_IRQn, 3, 0);
  HAL_NVIC_EnableIRQ(ADC1_COMP_IRQn);
}

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim_base) {
  // TIM7 (HAL time base) clock is enabled in HAL_InitTick()
  if (htim_base->Instance == TIM1) {
    __HAL_RCC_TIM1_CLK_ENABLE();
  } else if (htim_base->Instance == TIM2) {
    __HAL_RCC_TIM2_CLK_ENABLE();
  } else if (htim_base->Instance == TIM3) {
    __HAL_RCC_TIM3_CLK_ENABLE();
  } else if (htim_base->Instance == TIM15) {
    __HAL_RCC_TIM15_CLK_ENABLE();
  }
}
