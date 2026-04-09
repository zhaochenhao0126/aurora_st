/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "stm32f4xx_hal.h"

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
#define PSC_10Khz 2-1
#define ARR_10Khz 4200-1
#define LED0_Pin GPIO_PIN_14
#define LED0_GPIO_Port GPIOC
#define LED1_Pin GPIO_PIN_15
#define LED1_GPIO_Port GPIOC
#define NRF24L01L_CE_Pin GPIO_PIN_0
#define NRF24L01L_CE_GPIO_Port GPIOC
#define NRF24L01L_CS_Pin GPIO_PIN_1
#define NRF24L01L_CS_GPIO_Port GPIOC
#define NRF_24L01_IRQ_Pin GPIO_PIN_2
#define NRF_24L01_IRQ_GPIO_Port GPIOA
#define NRF_24L01_IRQ_EXTI_IRQn EXTI2_IRQn
#define MPU6050_SDA_Pin GPIO_PIN_6
#define MPU6050_SDA_GPIO_Port GPIOA
#define MPU6050_SCL_Pin GPIO_PIN_4
#define MPU6050_SCL_GPIO_Port GPIOC
#define EC_BR_Pin GPIO_PIN_5
#define EC_BR_GPIO_Port GPIOC
#define EC_AR_Pin GPIO_PIN_10
#define EC_AR_GPIO_Port GPIOB
#define EC_AR_EXTI_IRQn EXTI15_10_IRQn
#define EC_KEY_Pin GPIO_PIN_11
#define EC_KEY_GPIO_Port GPIOB
#define EC_KEY_EXTI_IRQn EXTI15_10_IRQn
#define SPI2_CS_Pin GPIO_PIN_12
#define SPI2_CS_GPIO_Port GPIOB
#define FLASH_CS_Pin GPIO_PIN_9
#define FLASH_CS_GPIO_Port GPIOC
#define SPI3_CS_Pin GPIO_PIN_15
#define SPI3_CS_GPIO_Port GPIOA
#define LCD_RESET_Pin GPIO_PIN_2
#define LCD_RESET_GPIO_Port GPIOD
#define LCD_CS_Pin GPIO_PIN_6
#define LCD_CS_GPIO_Port GPIOB
#define LCD_RS_Pin GPIO_PIN_7
#define LCD_RS_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
