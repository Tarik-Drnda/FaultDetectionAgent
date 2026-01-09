#ifndef MAIN_H
#define MAIN_H

#include "../AiAgent/Infrastructure/Boot/stm32f1xx.h"
#include <stdint.h>
#include <stdbool.h>

// GPIO Pin definitions
#define WARNING_LED_GPIO_Port   GPIOA
#define WARNING_LED_Pin         GPIO_PIN_5

#define SAFE_MODE_GPIO_Port     GPIOC
#define SAFE_MODE_Pin           GPIO_PIN_13

// GPIO Pin macros for compatibility
#define GPIO_PIN_0   (1U << 0)
#define GPIO_PIN_5   (1U << 5)
#define GPIO_PIN_13  (1U << 13)

// Function prototypes
void SystemClock_Config(void);
void Error_Handler(void);

#endif /* MAIN_H */
