#ifndef HARDWARE_INIT_H
#define HARDWARE_INIT_H

#include "stm32f1xx.h"
#include <stdint.h>

// Initialize all hardware peripherals
void Hardware_Init(void);

// ADC functions
void ADC_Init(void);
uint16_t ADC_Read(uint8_t channel);

// GPIO functions
void GPIO_Init(void);
void GPIO_TestLeds_Init(void);
void GPIO_WritePin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, uint8_t PinState);
void GPIO_TogglePin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);

/* Servo functions */
void Servo_Init(void);
void Servo_SetAngle(uint8_t angle);  /* 0-180 */

// Timing functions
void Delay_Ms(uint32_t ms);
uint32_t GetTick(void);

// Pin states
#define GPIO_PIN_RESET 0
#define GPIO_PIN_SET   1

// UART functions
void UART_Init(void);
void UART_SendByte(uint8_t data);
void UART_SendString(const char* str);


/* Servo pin */
#define SERVO_Pin            GPIO_PIN_8
#define SERVO_Port           GPIOA

/* Test LED pins */
#define LED_NORMAL_Pin       GPIO_PIN_0
#define LED_NORMAL_Port      GPIOB
#define LED_WARNING_Pin      GPIO_PIN_1
#define LED_WARNING_Port     GPIOB




#endif /* HARDWARE_INIT_H */
