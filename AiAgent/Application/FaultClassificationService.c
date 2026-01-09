#include "FaultClassificationService.h"
#include <stdbool.h>

void FaultClassifier_Init(FaultClassifier* classifier) {
    classifier->previous_state = FAULT_STATE_NORMAL;
    classifier->warning_counter = 0;
    classifier->critical_counter = 0;
    classifier->recovery_counter = 0;
}

FaultState FaultClassifier_Classify(
    FaultClassifier* classifier,
    const SystemMetrics* metrics,
    const SystemSettings* settings
) {
    // If invalid metrics, return previous state
    if (!metrics->is_valid) {
        return classifier->previous_state;
    }

    // Check critical conditions
    bool is_critical =
        (metrics->temperature_celsius >= settings->temp_critical_threshold) ||
        (metrics->voltage_volts <= settings->voltage_critical_low) ||
        (metrics->watchdog_resets >= settings->watchdog_critical_count);

    // Check warning conditions
    bool is_warning =
        (metrics->temperature_celsius >= settings->temp_warning_threshold) ||
        (metrics->voltage_volts <= settings->voltage_warning_low) ||
        (metrics->watchdog_resets >= settings->watchdog_warning_count);

    // State machine with anti-flapping
    FaultState new_state = classifier->previous_state;

    if (is_critical) {
        classifier->critical_counter++;
        classifier->warning_counter = 0;
        classifier->recovery_counter = 0;

        if (classifier->critical_counter >= settings->critical_persistence_count) {
            new_state = FAULT_STATE_CRITICAL;
        }
    }
    else if (is_warning) {
        classifier->warning_counter++;
        classifier->critical_counter = 0;
        classifier->recovery_counter = 0;

        if (classifier->warning_counter >= settings->warning_persistence_count) {
            new_state = FAULT_STATE_WARNING;
        }
    }
    else {
        // Recovery conditions
        classifier->recovery_counter++;
        classifier->critical_counter = 0;
        classifier->warning_counter = 0;

        if (classifier->recovery_counter >= settings->recovery_stability_count) {
            new_state = FAULT_STATE_NORMAL;
        }
    }

    classifier->previous_state = new_state;
    return new_state;
}

void FaultClassifier_Reset(FaultClassifier* classifier) {
    FaultClassifier_Init(classifier);
}
