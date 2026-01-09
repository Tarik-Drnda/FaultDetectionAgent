#include "Stm32SystemActuator.h"
#include "../Boot/HardwareInit.h"
#include "../../../Sources/main.h"

/* ============== PRIVATE VARIABLES ============== */

static uint8_t safe_mode_active = 0;

/* ============== PRIVATE FUNCTIONS ============== */

// Enter safe mode - CRITICAL state
static void EnterSafeMode_Impl(void* instance) {
    (void)instance;

    // Turn on safe mode LED (PC13 - active low na Blue Pill)
    GPIO_WritePin(SAFE_MODE_GPIO_Port, SAFE_MODE_Pin, GPIO_PIN_RESET);

    // Turn on warning LED stalno
    GPIO_WritePin(WARNING_LED_GPIO_Port, WARNING_LED_Pin, GPIO_PIN_SET);

    // Servo na 90° - ALARM pozicija 🚩
    Servo_SetAngle(90);

    safe_mode_active = 1;
}

// Signal warning - WARNING state
static void SignalWarning_Impl(void* instance) {
    (void)instance;

    // Toggle warning LED (blink efekat)
    GPIO_TogglePin(WARNING_LED_GPIO_Port, WARNING_LED_Pin);

    // Servo na 45° (samo ako nismo u CRITICAL)
    if (!safe_mode_active) {
        Servo_SetAngle(45);
    }
}

// Clear all warnings - NORMAL state
static void ClearWarnings_Impl(void* instance) {
    (void)instance;

    // Ugasi warning LED
    GPIO_WritePin(WARNING_LED_GPIO_Port, WARNING_LED_Pin, GPIO_PIN_RESET);

    // Ugasi safe mode LED (PC13 active low, SET = ugašeno)
    GPIO_WritePin(SAFE_MODE_GPIO_Port, SAFE_MODE_Pin, GPIO_PIN_SET);

    // Servo na 0° - normalna pozicija
    Servo_SetAngle(0);

    safe_mode_active = 0;
}

/* ============== PUBLIC FUNCTIONS ============== */

void Stm32Actuator_Init(Stm32SystemActuator* actuator) {
    actuator->base.EnterSafeMode = EnterSafeMode_Impl;
    actuator->base.SignalWarning = SignalWarning_Impl;
    actuator->base.ResetSystem = ClearWarnings_Impl;
    actuator->base.instance = actuator;

    // Postavi početno stanje - NORMAL
    safe_mode_active = 0;
    GPIO_WritePin(WARNING_LED_GPIO_Port, WARNING_LED_Pin, GPIO_PIN_RESET);
    GPIO_WritePin(SAFE_MODE_GPIO_Port, SAFE_MODE_Pin, GPIO_PIN_SET);
    Servo_SetAngle(0);
}

ISystemActuator* Stm32Actuator_AsInterface(Stm32SystemActuator* actuator) {
    return &actuator->base;
}
