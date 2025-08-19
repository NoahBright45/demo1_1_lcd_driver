/**
* @file led.h
 * @brief led驱动
 * @author wenc
 * @date 2025-03-16
 * @version v1.0.0
 * @attention
 * - Hardware dependence: STM32 series MCUs
 * - Modification log:
 *      2025-03-16: v1.0.0: led驱动
 */

#ifndef __LED_H_
#define __LED_H_

#include "main.h"


#define LED1_TOGGLE() HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin)
#define LED1_ON() HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET)
#define LED1_OFF() HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET)


#ifdef LED2_Pin
#define LED2_TOGGLE() HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin)
#define LED2_ON() HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET)
#define LED2_OFF() HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET)
#endif

#ifdef LED3_Pin
#define LED3_TOGGLE() HAL_GPIO_TogglePin(LED3_GPIO_Port, LED3_Pin)
#define LED3_ON() HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_SET)
#define LED3_OFF() HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_RESET)
#endif

#ifdef LED4_Pin
#define LED4_TOGGLE() HAL_GPIO_TogglePin(LED4_GPIO_Port, LED4_Pin)
#define LED4_ON() HAL_GPIO_WritePin(LED4_GPIO_Port, LED4_Pin, GPIO_PIN_SET)
#define LED4_OFF() HAL_GPIO_WritePin(LED4_GPIO_Port, LED4_Pin, GPIO_PIN_RESET)
#endif

#endif
