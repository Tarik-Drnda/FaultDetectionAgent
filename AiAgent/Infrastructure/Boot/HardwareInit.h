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
void GPIO_WritePin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, uint8_t PinState);
void GPIO_TogglePin(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);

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

#endif /* HARDWARE_INIT_H */
