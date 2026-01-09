#include "Stm32SystemActuator.h"
#include "../Boot/HardwareInit.h"
#include "../../../Sources/main.h"

// Enter safe mode - turn on safe mode indicator
static void EnterSafeMode_Impl(void* instance) {
    (void)instance;

    // Turn on safe mode LED
    GPIO_WritePin(SAFE_MODE_GPIO_Port, SAFE_MODE_Pin, GPIO_PIN_SET);
}

// Signal warning - toggle warning LED
static void SignalWarning_Impl(void* instance) {
    (void)instance;

    // Toggle warning LED
    GPIO_TogglePin(WARNING_LED_GPIO_Port, WARNING_LED_Pin);
}

// Reset system - perform software reset
static void ResetSystem_Impl(void* instance) {
    (void)instance;

    // Perform NVIC system reset
    NVIC_SystemReset();
}

void Stm32Actuator_Init(Stm32SystemActuator* actuator) {
    actuator->base.EnterSafeMode = EnterSafeMode_Impl;
    actuator->base.SignalWarning = SignalWarning_Impl;
    actuator->base.ResetSystem = ResetSystem_Impl;
    actuator->base.instance = actuator;
}

ISystemActuator* Stm32Actuator_AsInterface(Stm32SystemActuator* actuator) {
    return &actuator->base;
}
