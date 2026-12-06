/**
 ******************************************************************************
 * @file    stm32f0xx_hal_timebase_TIM.c
 * @brief   HAL time base based on the hardware TIM.
 ******************************************************************************
 * This notice applies to any and all portions of this file
 * that are not between comment pairs USER CODE BEGIN and
 * USER CODE END. Other portions of this file, whether
 * inserted by the user or by software development tools
 * are owned by their respective copyright owners.
 *
 * Copyright (c) 2017 STMicroelectronics International N.V.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted, provided that the following conditions are met:
 *
 * 1. Redistribution of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 * 3. Neither the name of STMicroelectronics nor the names of other
 *    contributors to this software may be used to endorse or promote products
 *    derived from this software without specific written permission.
 * 4. This software, including modifications and/or derivative works of this
 *    software, must execute solely and exclusively on microcontroller or
 *    microprocessor devices manufactured by or for STMicroelectronics.
 * 5. Redistribution and use of this software other than as permitted under
 *    this license is void and will automatically terminate your rights under
 *    this license.
 *
 * THIS SOFTWARE IS PROVIDED BY STMICROELECTRONICS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS, IMPLIED OR STATUTORY WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A
 * PARTICULAR PURPOSE AND NON-INFRINGEMENT OF THIRD PARTY INTELLECTUAL PROPERTY
 * RIGHTS ARE DISCLAIMED TO THE FULLEST EXTENT PERMITTED BY LAW. IN NO EVENT
 * SHALL STMICROELECTRONICS OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA,
 * OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
 * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 ******************************************************************************
 */


/*
 * HAL time base on TIM7 (a basic timer) for the STM32F072.
 * TIM7 has no outputs or ADC trigger, so using it for the HAL tick leaves
 * TIM1/TIM2/TIM3/TIM15 free for the tip PWM and ADC triggering.
 * The 1 ms update interrupt is routed to HAL_IncTick() by
 * HAL_TIM_PeriodElapsedCallback() in BSP.cpp.
 */

#include "stm32f0xx_hal.h"
#include "stm32f0xx_hal_tim.h"

TIM_HandleTypeDef htimTick;

HAL_StatusTypeDef HAL_InitTick(uint32_t TickPriority) {
  RCC_ClkInitTypeDef clkconfig;
  uint32_t           uwTimclock;
  uint32_t           uwPrescalerValue;
  uint32_t           pFLatency;
  HAL_StatusTypeDef  status;

  // Cortex-M0 only has 4 priority levels
  if (TickPriority >= (1UL << __NVIC_PRIO_BITS)) {
    return HAL_ERROR;
  }

  /* Enable TIM7 clock */
  __HAL_RCC_TIM7_CLK_ENABLE();

  /* Get clock configuration */
  HAL_RCC_GetClockConfig(&clkconfig, &pFLatency);

  /* Compute TIM7 clock: timers run at 2x PCLK when the APB prescaler is not 1 */
  if (clkconfig.APB1CLKDivider == RCC_HCLK_DIV1) {
    uwTimclock = HAL_RCC_GetPCLK1Freq();
  } else {
    uwTimclock = 2U * HAL_RCC_GetPCLK1Freq();
  }

  /* Compute the prescaler value to have TIM7 counter clock equal to 1MHz */
  uwPrescalerValue = (uint32_t)((uwTimclock / 1000000U) - 1U);

  /* Initialize TIM7 */
  htimTick.Instance = TIM7;

  /* Initialize TIMx peripheral as follow:
   + Period = [(TIM7CLK/1000) - 1]. to have a (1/1000) s time base.
   + Prescaler = (uwTimclock/1000000 - 1) to have a 1MHz counter clock.
   + ClockDivision = 0
   + Counter direction = Up
   */
  htimTick.Init.Period            = (1000000U / 1000U) - 1U;
  htimTick.Init.Prescaler         = uwPrescalerValue;
  htimTick.Init.ClockDivision     = 0U;
  htimTick.Init.CounterMode       = TIM_COUNTERMODE_UP;
  htimTick.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  status                          = HAL_TIM_Base_Init(&htimTick);
  if (status == HAL_OK) {
    /* Start the TIM time Base generation in interrupt mode */
    status = HAL_TIM_Base_Start_IT(&htimTick);
    if (status == HAL_OK) {
      /* Configure and enable the TIM7 global interrupt */
      HAL_NVIC_SetPriority(TIM7_IRQn, TickPriority, 0);
      HAL_NVIC_EnableIRQ(TIM7_IRQn);
      uwTickPrio = TickPriority;
    }
  }

  /* Return function status */
  return status;
}

void HAL_SuspendTick(void) {
  /* Disable TIM7 update Interrupt */
  __HAL_TIM_DISABLE_IT(&htimTick, TIM_IT_UPDATE);
}

void HAL_ResumeTick(void) {
  /* Enable TIM7 Update interrupt */
  __HAL_TIM_ENABLE_IT(&htimTick, TIM_IT_UPDATE);
}
