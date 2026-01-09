#include "UartStatusPublisher.h"
#include "../Boot/HardwareInit.h"
#include <stdio.h>

// Helper to convert float to string
static void FloatToString(float value, char* buffer, int decimals) {
    int integer = (int)value;
    int fraction = (int)((value - integer) * 1000);
    if (fraction < 0) fraction = -fraction;

    sprintf(buffer, "%d.%03d", integer, fraction);
}

void UartStatusPublisher_Init(void) {
    // Nothing to initialize - UART already initialized by Hardware_Init()
}

void UartStatusPublisher_Publish(const FaultTickResult* result) {
    char buffer[128];
    char temp_str[16];
    char volt_str[16];

    // Convert floats to strings
    FloatToString(result->metrics.temperature_celsius, temp_str, 2);
    FloatToString(result->metrics.voltage_volts, volt_str, 3);

    // Format status message
    const char* state_names[] = {"NORMAL", "WARNING", "CRITICAL"};

    sprintf(buffer, "[Tick %lu] State: %-8s | Temp: %s C | Voltage: %s V | Actions: 0x%02X\r\n",
            (unsigned long)result->tick_number,
            state_names[result->current_state],
            temp_str,
            volt_str,
            (unsigned int)result->actions);

    // Send via UART
    UART_SendString(buffer);
}
