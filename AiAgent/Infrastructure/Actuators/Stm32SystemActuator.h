#ifndef STM32_SYSTEM_ACTUATOR_H
#define STM32_SYSTEM_ACTUATOR_H

#include "ISystemActuator.h"

typedef struct {
    ISystemActuator base;
} Stm32SystemActuator;

void Stm32Actuator_Init(Stm32SystemActuator* actuator);

ISystemActuator* Stm32Actuator_AsInterface(Stm32SystemActuator* actuator);

#endif /* STM32_SYSTEM_ACTUATOR_H */
