#include "Stm32SystemMetricsProvider.h"
#include "../Boot/HardwareInit.h"

// Temperature sensor calibration for STM32F1
#define V25 1.43f          // Voltage at 25°C
#define AVG_SLOPE 0.0043f  // mV/°C
#define VREF 3.3f          // Reference voltage

// ADC channels
#define ADC_CHANNEL_0           0   // External voltage sensor
#define ADC_CHANNEL_TEMPSENSOR  16  // Internal temperature

// Read temperature from internal sensor
static float ReadTemperature(void) {
    // Read temperature sensor ADC channel
    uint16_t adc_value = ADC_Read(ADC_CHANNEL_TEMPSENSOR);

    // Convert to voltage
    float voltage = ((float)adc_value / 4095.0f) * VREF;

    // Calculate temperature using datasheet formula
    float temperature = ((V25 - voltage) / AVG_SLOPE) + 25.0f;

    return temperature;
}

// Read voltage from external channel
static float ReadVoltage(void) {
    // Read ADC channel 0 (PA0)
    uint16_t adc_value = ADC_Read(ADC_CHANNEL_0);

    // Convert to voltage
    float voltage = ((float)adc_value / 4095.0f) * VREF;

    return voltage;
}

// Implementation of ReadMetrics interface
static SystemMetrics ReadMetrics_Impl(void* instance) {
    Stm32SystemMetricsProvider* provider = (Stm32SystemMetricsProvider*)instance;

    SystemMetrics metrics;
    metrics.temperature_celsius = ReadTemperature();
    metrics.voltage_volts = ReadVoltage();
    metrics.watchdog_resets = provider->watchdog_counter;
    metrics.task_exec_time_ms = 0;
    metrics.timestamp_ms = GetTick();
    metrics.is_valid = true;

    return metrics;
}

void Stm32MetricsProvider_Init(Stm32SystemMetricsProvider* provider) {
    provider->watchdog_counter = 0;
    provider->base.ReadMetrics = ReadMetrics_Impl;
    provider->base.instance = provider;
}

ISystemMetricsProvider* Stm32MetricsProvider_AsInterface(
    Stm32SystemMetricsProvider* provider
) {
    return &provider->base;
}
