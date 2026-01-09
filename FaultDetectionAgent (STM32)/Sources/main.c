/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Fault Detection AI Agent - IMPROVED VERSION
  *
  * IMPROVEMENTS:
  * - JSON output format (robust parsing)
  * - Confidence levels
  * - Decision explanations
  * - Adaptive learning
  * - Heartbeat mechanism
  * - Command processing
  ******************************************************************************
  */

#include "main.h"
#include <stddef.h>
#include <string.h>
#include <stdio.h>

/* Agent imports */
#include "../AiAgent/Runner/FaultDetectionAgentRunner.h"
#include "../AiAgent/Infrastructure/Sensors/Stm32SystemMetricsProvider.h"
#include "../AiAgent/Infrastructure/Actuators/Stm32SystemActuator.h"
#include "../AiAgent/Infrastructure/Boot/HardwareInit.h"

/* Private variables ---------------------------------------------------------*/
FaultDetectionAgentRunner g_agent_runner;
Stm32SystemMetricsProvider g_metrics_provider;
Stm32SystemActuator g_actuator;

/* Heartbeat counter */
static uint8_t heartbeat_seq = 0;
static uint32_t uptime_seconds = 0;
static uint32_t last_heartbeat_tick = 0;

/* Private function prototypes -----------------------------------------------*/
void Error_Handler(void);
void SendJsonOutput(FaultTickResult* result);
void SendHeartbeat(void);

/**
  * @brief  Send agent data in JSON format (ROBUST PARSING)
  */
void SendJsonOutput(FaultTickResult* result) {
    char buffer[384];  /* Povećan buffer */

    /* Convert floats to integers for JSON (avoids float printf) */
    int temp_int = (int)result->metrics.temperature_celsius;
    int temp_dec = (int)((result->metrics.temperature_celsius - temp_int) * 100);
    if (temp_dec < 0) temp_dec = -temp_dec;

    int volt_int = (int)result->metrics.voltage_volts;
    int volt_dec = (int)((result->metrics.voltage_volts - volt_int) * 100);
    if (volt_dec < 0) volt_dec = -volt_dec;

    int baseline_temp_int = (int)result->learning.learned_temp_baseline;
    int baseline_temp_dec = (int)((result->learning.learned_temp_baseline - baseline_temp_int) * 10);
    if (baseline_temp_dec < 0) baseline_temp_dec = -baseline_temp_dec;

    int baseline_volt_int = (int)result->learning.learned_volt_baseline;
    int baseline_volt_dec = (int)((result->learning.learned_volt_baseline - baseline_volt_int) * 10);
    if (baseline_volt_dec < 0) baseline_volt_dec = -baseline_volt_dec;

    /* State string */
    const char* state_str;
    switch(result->current_state) {
        case FAULT_STATE_NORMAL: state_str = "NORMAL"; break;
        case FAULT_STATE_WARNING: state_str = "WARNING"; break;
        case FAULT_STATE_CRITICAL: state_str = "CRITICAL"; break;
        default: state_str = "UNKNOWN"; break;
    }

    /* Build JSON string - skraćena verzija explanation-a */
    char short_expl[32];
    strncpy(short_expl, result->explanation, 31);
    short_expl[31] = '\0';

    /* Build JSON */
    snprintf(buffer, sizeof(buffer),
        "{\"t\":%lu,"
        "\"s\":\"%s\","
        "\"temp\":%d.%02d,"
        "\"volt\":%d.%02d,"
        "\"c\":%u,"
        "\"r\":%u,"
        "\"e\":\"%s\","
        "\"tt\":%d,"
        "\"tv\":%d,"
        "\"l\":{\"n\":%lu,\"a\":%lu,\"bt\":%d.%d,\"bv\":%d.%d,\"w\":%u},"
        "\"h\":%u,"
        "\"u\":%lu}\r\n",
        result->tick_number,
        state_str,
        temp_int, temp_dec,
        volt_int, volt_dec,
        (unsigned)result->confidence_percent,
        (unsigned)result->decision_reason,
        short_expl,
        (int)result->temp_trend,
        (int)result->volt_trend,
        result->learning.total_samples,
        result->learning.threshold_adjustments,
        baseline_temp_int, baseline_temp_dec,
        baseline_volt_int, baseline_volt_dec,
        (unsigned)result->learning.warmup_complete,
        (unsigned)result->heartbeat_seq,
        result->uptime_seconds
    );

    UART_SendString(buffer);
}

/**
  * @brief  Send heartbeat message
  */
void SendHeartbeat(void) {
    char buffer[64];
    snprintf(buffer, sizeof(buffer),
        "{\"type\":\"heartbeat\",\"seq\":%d,\"up\":%lu}\r\n",
        heartbeat_seq, uptime_seconds);
    UART_SendString(buffer);
    heartbeat_seq++;
}

/**
  * @brief  The application entry point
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

    /* Send startup message in JSON format */
    UART_SendString("{\"type\":\"startup\",\"msg\":\"STM32 Agent Started\",\"version\":\"2.0\"}\r\n");

    uint32_t tick_count = 0;

    /* Infinite agent loop */
    while (1)
    {
        /* Execute one agent tick (Sense → Think → Act → Learn) */
        FaultTickResult* result = FaultRunner_Step(&g_agent_runner);

        if (result != NULL) {
            /* Add heartbeat and uptime info */
            result->heartbeat_seq = heartbeat_seq;
            result->uptime_seconds = uptime_seconds;
            
            /* Send JSON output */
            SendJsonOutput(result);
            
            /* Update LED based on state */
            switch (result->current_state) {
                case FAULT_STATE_NORMAL:
                    GPIO_WritePin(WARNING_LED_GPIO_Port, WARNING_LED_Pin, GPIO_PIN_RESET);
                    break;

                case FAULT_STATE_WARNING:
                    GPIO_TogglePin(WARNING_LED_GPIO_Port, WARNING_LED_Pin);
                    break;

                case FAULT_STATE_CRITICAL:
                    GPIO_WritePin(WARNING_LED_GPIO_Port, WARNING_LED_Pin, GPIO_PIN_SET);
                    break;
            }

            /* Send heartbeat every 10 ticks (5 seconds) */
            tick_count++;
            if (tick_count - last_heartbeat_tick >= 10) {
                SendHeartbeat();
                last_heartbeat_tick = tick_count;
            }
        }

        /* Update uptime */
        uptime_seconds = GetTick() / 1000;

        /* Delay between agent ticks - 500ms = 2 Hz */
        Delay_Ms(500);
    }
}

/**
  * @brief  Error handler
  */
void Error_Handler(void)
{
    UART_SendString("{\"type\":\"error\",\"msg\":\"Fatal error occurred\"}\r\n");

    __disable_irq();
    while (1)
    {
        GPIO_TogglePin(WARNING_LED_GPIO_Port, WARNING_LED_Pin);
        GPIO_TogglePin(SAFE_MODE_GPIO_Port, SAFE_MODE_Pin);
        Delay_Ms(100);
    }
}
