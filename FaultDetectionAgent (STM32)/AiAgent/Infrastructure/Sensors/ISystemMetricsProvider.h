#ifndef I_SYSTEM_METRICS_PROVIDER_H
#define I_SYSTEM_METRICS_PROVIDER_H

#include "../../Domain/SystemMetrics.h"

// Interface for reading system metrics
typedef struct ISystemMetricsProvider ISystemMetricsProvider;

struct ISystemMetricsProvider {
    SystemMetrics (*ReadMetrics)(void* instance);
    void* instance;
};

// Helper function to call interface
static inline SystemMetrics ISystemMetricsProvider_ReadMetrics(
    ISystemMetricsProvider* provider
) {
    return provider->ReadMetrics(provider->instance);
}

#endif /* I_SYSTEM_METRICS_PROVIDER_H */
