#ifndef SYSTEM_SETTINGS_H
#define SYSTEM_SETTINGS_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    // Temperature thresholds
    float temp_warning_threshold;
    float temp_critical_threshold;

    // Voltage thresholds
    float voltage_warning_low;
    float voltage_critical_low;

    // Watchdog thresholds
    uint32_t watchdog_warning_count;
    uint32_t watchdog_critical_count;

    // Tolerance settings
    uint32_t warning_persistence_count;
    uint32_t critical_persistence_count;
    uint32_t recovery_stability_count;

    // Learning parameters
    bool learning_enabled;
    float adaptation_rate;
} SystemSettings;

// Initialize with default values
static inline void SystemSettings_Init(SystemSettings* settings) {
    settings->temp_warning_threshold = 75.0f;
    settings->temp_critical_threshold = 85.0f;
    settings->voltage_warning_low = 3.0f;
    settings->voltage_critical_low = 2.8f;
    settings->watchdog_warning_count = 3;
    settings->watchdog_critical_count = 5;
    settings->warning_persistence_count = 3;
    settings->critical_persistence_count = 2;
    settings->recovery_stability_count = 5;
    settings->learning_enabled = true;
    settings->adaptation_rate = 0.1f;
}

#endif /* SYSTEM_SETTINGS_H */
