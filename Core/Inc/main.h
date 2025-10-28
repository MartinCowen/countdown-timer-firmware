/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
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
#include "stm32c0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdint.h>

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
#define WAKE_Pin GPIO_PIN_13
#define WAKE_GPIO_Port GPIOC
#define WAKE_EXTI_IRQn EXTI4_15_IRQn
#define BUTTON_3M_Pin GPIO_PIN_3
#define BUTTON_3M_GPIO_Port GPIOF
#define BUTTON_10S_Pin GPIO_PIN_0
#define BUTTON_10S_GPIO_Port GPIOF
#define BUTTON_30S_Pin GPIO_PIN_1
#define BUTTON_30S_GPIO_Port GPIOF
#define opt0_Pin GPIO_PIN_0
#define opt0_GPIO_Port GPIOA
#define opt1_Pin GPIO_PIN_1
#define opt1_GPIO_Port GPIOA
#define opt2_Pin GPIO_PIN_2
#define opt2_GPIO_Port GPIOA
#define opt3_Pin GPIO_PIN_3
#define opt3_GPIO_Port GPIOA
#define opt4_Pin GPIO_PIN_4
#define opt4_GPIO_Port GPIOA
#define opt4_EXTI_IRQn EXTI4_15_IRQn
#define opt5_Pin GPIO_PIN_5
#define opt5_GPIO_Port GPIOA
#define opt6_Pin GPIO_PIN_6
#define opt6_GPIO_Port GPIOA
#define opt7_Pin GPIO_PIN_7
#define opt7_GPIO_Port GPIOA
#define SEG_C_Pin GPIO_PIN_0
#define SEG_C_GPIO_Port GPIOB
#define SEG_D_Pin GPIO_PIN_1
#define SEG_D_GPIO_Port GPIOB
#define SEG_E_Pin GPIO_PIN_2
#define SEG_E_GPIO_Port GPIOB
#define LED6_Pin GPIO_PIN_10
#define LED6_GPIO_Port GPIOB
#define LED7_Pin GPIO_PIN_11
#define LED7_GPIO_Port GPIOB
#define LED8_Pin GPIO_PIN_12
#define LED8_GPIO_Port GPIOB
#define LED9_Pin GPIO_PIN_13
#define LED9_GPIO_Port GPIOB
#define LED10_Pin GPIO_PIN_14
#define LED10_GPIO_Port GPIOB
#define SPK_Pin GPIO_PIN_15
#define SPK_GPIO_Port GPIOB
#define SEG_A_Pin GPIO_PIN_8
#define SEG_A_GPIO_Port GPIOA
#define D4_SEL_Pin GPIO_PIN_9
#define D4_SEL_GPIO_Port GPIOA
#define DRV_OPTION_Pin GPIO_PIN_6
#define DRV_OPTION_GPIO_Port GPIOC
#define BUTTON_1M_Pin GPIO_PIN_7
#define BUTTON_1M_GPIO_Port GPIOC
#define D1_SEL_Pin GPIO_PIN_10
#define D1_SEL_GPIO_Port GPIOA
#define D2_SEL_Pin GPIO_PIN_11
#define D2_SEL_GPIO_Port GPIOA
#define D3_SEL_Pin GPIO_PIN_12
#define D3_SEL_GPIO_Port GPIOA
#define SEG_B_Pin GPIO_PIN_15
#define SEG_B_GPIO_Port GPIOA
#define BUTTON_5M_Pin GPIO_PIN_0
#define BUTTON_5M_GPIO_Port GPIOD
#define BUTTON_10M_Pin GPIO_PIN_1
#define BUTTON_10M_GPIO_Port GPIOD
#define BUTTON_15M_Pin GPIO_PIN_2
#define BUTTON_15M_GPIO_Port GPIOD
#define BUTTON_CANCEL_Pin GPIO_PIN_3
#define BUTTON_CANCEL_GPIO_Port GPIOD
#define SEG_G_Pin GPIO_PIN_3
#define SEG_G_GPIO_Port GPIOB
#define SEG_F_Pin GPIO_PIN_4
#define SEG_F_GPIO_Port GPIOB
#define LED1_Pin GPIO_PIN_5
#define LED1_GPIO_Port GPIOB
#define LED2_Pin GPIO_PIN_6
#define LED2_GPIO_Port GPIOB
#define LED3_Pin GPIO_PIN_7
#define LED3_GPIO_Port GPIOB
#define LED4_Pin GPIO_PIN_8
#define LED4_GPIO_Port GPIOB
#define LED5_Pin GPIO_PIN_9
#define LED5_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
