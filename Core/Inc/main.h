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
#include "stm32f1xx_hal.h"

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
#define ADC_TEMP_Pin GPIO_PIN_0
#define ADC_TEMP_GPIO_Port GPIOA
#define SYS_LED_Pin GPIO_PIN_1
#define SYS_LED_GPIO_Port GPIOA
#define LED1_RED_Pin GPIO_PIN_4
#define LED1_RED_GPIO_Port GPIOA
#define LED1_GRN_Pin GPIO_PIN_5
#define LED1_GRN_GPIO_Port GPIOA
#define LED2_RED_Pin GPIO_PIN_6
#define LED2_RED_GPIO_Port GPIOA
#define LED2_GRN_Pin GPIO_PIN_7
#define LED2_GRN_GPIO_Port GPIOA
#define H2S_MEMB_Pin GPIO_PIN_0
#define H2S_MEMB_GPIO_Port GPIOB
#define CO_MEMB_Pin GPIO_PIN_1
#define CO_MEMB_GPIO_Port GPIOB
#define O2_MEMB_Pin GPIO_PIN_2
#define O2_MEMB_GPIO_Port GPIOB
#define ADC_I2C_SCL_Pin GPIO_PIN_10
#define ADC_I2C_SCL_GPIO_Port GPIOB
#define ADC_I2C_SDA_Pin GPIO_PIN_11
#define ADC_I2C_SDA_GPIO_Port GPIOB
#define RDY_HC_Pin GPIO_PIN_12
#define RDY_HC_GPIO_Port GPIOB
#define RDY_OC_Pin GPIO_PIN_13
#define RDY_OC_GPIO_Port GPIOB
#define EEP_WP_Pin GPIO_PIN_14
#define EEP_WP_GPIO_Port GPIOB
#define RS485_DIR_Pin GPIO_PIN_8
#define RS485_DIR_GPIO_Port GPIOA
#define RS485_TX_Pin GPIO_PIN_9
#define RS485_TX_GPIO_Port GPIOA
#define RS485_RX_Pin GPIO_PIN_10
#define RS485_RX_GPIO_Port GPIOA
#define AFE_I2C_SCL_Pin GPIO_PIN_6
#define AFE_I2C_SCL_GPIO_Port GPIOB
#define AFE_I2C_SDA_Pin GPIO_PIN_7
#define AFE_I2C_SDA_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
