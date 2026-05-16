/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  ** This notice applies to any and all portions of this file
  * that are not between comment pairs USER CODE BEGIN and
  * USER CODE END. Other portions of this file, whether 
  * inserted by the user or by software development tools
  * are owned by their respective copyright owners.
  *
  * COPYRIGHT(c) 2018 STMicroelectronics
  *
  * Redistribution and use in source and binary forms, with or without modification,
  * are permitted provided that the following conditions are met:
  *   1. Redistributions of source code must retain the above copyright notice,
  *      this list of conditions and the following disclaimer.
  *   2. Redistributions in binary form must reproduce the above copyright notice,
  *      this list of conditions and the following disclaimer in the documentation
  *      and/or other materials provided with the distribution.
  *   3. Neither the name of STMicroelectronics nor the names of its contributors
  *      may be used to endorse or promote products derived from this software
  *      without specific prior written permission.
  *
  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
  * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
  * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
  * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
  * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f0xx_hal.h"
#include "stm32f0xx_ll_dma.h"
#include "stm32f0xx_ll_usart.h"
#include "stm32f0xx_ll_rcc.h"
#include "stm32f0xx_ll_bus.h"
#include "stm32f0xx_ll_cortex.h"
#include "stm32f0xx_ll_system.h"
#include "stm32f0xx_ll_utils.h"
#include "stm32f0xx_ll_pwr.h"
#include "stm32f0xx_ll_gpio.h"

#include "stm32f0xx_ll_exti.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define UP_KEY_Pin GPIO_PIN_13
#define UP_KEY_GPIO_Port GPIOC
#define SET_KEY_Pin GPIO_PIN_0
#define SET_KEY_GPIO_Port GPIOC
#define USART2_DIR_Pin GPIO_PIN_1
#define USART2_DIR_GPIO_Port GPIOA
#define SEL3_Pin GPIO_PIN_4
#define SEL3_GPIO_Port GPIOF
#define DOWN_KEY_Pin GPIO_PIN_5
#define DOWN_KEY_GPIO_Port GPIOF
#define E_Pin GPIO_PIN_4
#define E_GPIO_Port GPIOA
#define A_Pin GPIO_PIN_5
#define A_GPIO_Port GPIOA
#define D_Pin GPIO_PIN_6
#define D_GPIO_Port GPIOA
#define SEL1_Pin GPIO_PIN_7
#define SEL1_GPIO_Port GPIOA
#define DP_Pin GPIO_PIN_4
#define DP_GPIO_Port GPIOC
#define SEL2_Pin GPIO_PIN_5
#define SEL2_GPIO_Port GPIOC
#define C_Pin GPIO_PIN_0
#define C_GPIO_Port GPIOB
#define F_Pin GPIO_PIN_1
#define F_GPIO_Port GPIOB
#define G_Pin GPIO_PIN_2
#define G_GPIO_Port GPIOB
#define B_Pin GPIO_PIN_10
#define B_GPIO_Port GPIOB
#define SEL4_Pin GPIO_PIN_11
#define SEL4_GPIO_Port GPIOB
#define RELAY1_Pin GPIO_PIN_12
#define RELAY1_GPIO_Port GPIOB
#define LEFT_KEY_Pin GPIO_PIN_13
#define LEFT_KEY_GPIO_Port GPIOB
#define TAB1_Pin GPIO_PIN_14
#define TAB1_GPIO_Port GPIOB
#define TAB2_Pin GPIO_PIN_15
#define TAB2_GPIO_Port GPIOB
#define TAB3_Pin GPIO_PIN_6
#define TAB3_GPIO_Port GPIOC
#define RIGHT_KEY_Pin GPIO_PIN_7
#define RIGHT_KEY_GPIO_Port GPIOC
#define RELAY2_Pin GPIO_PIN_8
#define RELAY2_GPIO_Port GPIOC
#define RELAY3_Pin GPIO_PIN_9
#define RELAY3_GPIO_Port GPIOC
#define RELAY4_Pin GPIO_PIN_11
#define RELAY4_GPIO_Port GPIOA
#define ALARM_PIN_Pin GPIO_PIN_15
#define ALARM_PIN_GPIO_Port GPIOA
#define DETECT2_Pin GPIO_PIN_2
#define DETECT2_GPIO_Port GPIOD
#define DETECT1_Pin GPIO_PIN_3
#define DETECT1_GPIO_Port GPIOB
#define LM2576_RESET_Pin GPIO_PIN_5
#define LM2576_RESET_GPIO_Port GPIOB
#define DETECT3_Pin GPIO_PIN_6
#define DETECT3_GPIO_Port GPIOB
#define POWER_KEY_SIM_Pin GPIO_PIN_7
#define POWER_KEY_SIM_GPIO_Port GPIOB
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
