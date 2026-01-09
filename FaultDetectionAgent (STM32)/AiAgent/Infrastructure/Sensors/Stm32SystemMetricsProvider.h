#ifndef STM32_SYSTEM_METRICS_PROVIDER_H
#define STM32_SYSTEM_METRICS_PROVIDER_H

#include "ISystemMetricsProvider.h"
#include <stdint.h>

typedef struct {
    ISystemMetricsProvider base;
    uint32_t watchdog_counter;
} Stm32SystemMetricsProvider;

void Stm32MetricsProvider_Init(Stm32SystemMetricsProvider* provider);

ISystemMetricsProvider* Stm32MetricsProvider_AsInterface(
    Stm32SystemMetricsProvider* provider
);

#endif /* STM32_SYSTEM_METRICS_PROVIDER_H */
