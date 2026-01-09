/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Fault Detection AI Agent - Main Entry Point
  ******************************************************************************
  */

#include "main.h"
#include <stddef.h>
#include <string.h>
#include <stdio.h>

// Agent imports
#include "../AiAgent/Runner/FaultDetectionAgentRunner.h"
#include "../AiAgent/Infrastructure/Sensors/Stm32SystemMetricsProvider.h"
#include "../AiAgent/Infrastructure/Actuators/Stm32SystemActuator.h"
#include "../AiAgent/Infrastructure/Boot/HardwareInit.h"

/* Private variables ---------------------------------------------------------*/
FaultDetectionAgentRunner g_agent_runner;
Stm32SystemMetricsProvider g_metrics_provider;
Stm32SystemActuator g_actuator;

/* Private function prototypes -----------------------------------------------*/
void Error_Handler(void);

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
    /* Initialize all hardware (includes UART1) */
    Hardware_Init();

    /* Initialize infrastructure components */
    Stm32MetricsProvider_Init(&g_metrics_provider);
    Stm32Actuator_Init(&g_actuator);

    /* Initialize AI Agent Runner */
    FaultRunner_Init(
        &g_agent_runner,
        Stm32MetricsProvider_AsInterface(&g_metrics_provider),
        Stm32Actuator_AsInterface(&g_actuator)
    );

    /* Blink LED 3 times to indicate startup */
    for (int i = 0; i < 3; i++) {
        GPIO_WritePin(WARNING_LED_GPIO_Port, WARNING_LED_Pin, GPIO_PIN_SET);
        Delay_Ms(200);
        GPIO_WritePin(WARNING_LED_GPIO_Port, WARNING_LED_Pin, GPIO_PIN_RESET);
        Delay_Ms(200);
    }

    /* Send UART startup message */
    UART_SendString("STM32 Agent Started\r\n");

    /* Infinite agent loop */
    while (1)
    {
        /* Execute one agent tick (Sense → Think → Act → Learn) */
        FaultTickResult* result = FaultRunner_Step(&g_agent_runner);

        if (result != NULL) {
            char buffer[128];
            
            // Convert float to integer parts (avoids -u _printf_float)
            int temp_int = (int)result->metrics.temperature_celsius;
            int temp_dec = (int)((result->metrics.temperature_celsius - temp_int) * 100);
            if (temp_dec < 0) temp_dec = -temp_dec;
            
            int volt_int = (int)result->metrics.voltage_volts;
            int volt_dec = (int)((result->metrics.voltage_volts - volt_int) * 1000);
            if (volt_dec < 0) volt_dec = -volt_dec;
            
            snprintf(buffer, sizeof(buffer),
                     "[Tick %lu] State: %d | Temp: %d.%02d C | Voltage: %d.%03d V\r\n",
                     result->tick_number,
                     result->current_state,
                     temp_int, temp_dec,
                     volt_int, volt_dec);

            // Send via UART (goes to ESP32, then to PC)
            UART_SendString(buffer);

            switch (result->current_state) {
                case FAULT_STATE_NORMAL:
                    // LED OFF in normal state
                    GPIO_WritePin(WARNING_LED_GPIO_Port, WARNING_LED_Pin, GPIO_PIN_RESET);
                    break;

                case FAULT_STATE_WARNING:
                    // LED TOGGLE in warning state
                    GPIO_TogglePin(WARNING_LED_GPIO_Port, WARNING_LED_Pin);
                    break;

                case FAULT_STATE_CRITICAL:
                    // LED ON constantly in critical state
                    GPIO_WritePin(WARNING_LED_GPIO_Port, WARNING_LED_Pin, GPIO_PIN_SET);
                    break;
            }
        }

        /* Delay between agent ticks - 500ms = 2 Hz */
        Delay_Ms(500);
    }
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
        GPIO_TogglePin(WARNING_LED_GPIO_Port, WARNING_LED_Pin);
        GPIO_TogglePin(SAFE_MODE_GPIO_Port, SAFE_MODE_Pin);
        Delay_Ms(100);
    }
}
