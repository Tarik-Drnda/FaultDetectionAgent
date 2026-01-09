#include "FaultLearningService.h"

void FaultLearning_Init(FaultLearning* learning) {
    learning->total_warnings = 0;
    learning->total_criticals = 0;
    learning->total_ticks = 0;
    learning->avg_temperature = 0.0f;
    learning->avg_voltage = 0.0f;
}

void FaultLearning_Update(
    FaultLearning* learning,
    const SystemMetrics* metrics,
    FaultState state,
    SystemSettings* settings
) {
    if (!settings->learning_enabled || !metrics->is_valid) {
        return;
    }

    learning->total_ticks++;

    // Update statistics
    if (state == FAULT_STATE_WARNING) {
        learning->total_warnings++;
    }
    else if (state == FAULT_STATE_CRITICAL) {
        learning->total_criticals++;
    }

    // Update running averages (exponential moving average)
    float alpha = settings->adaptation_rate;
    learning->avg_temperature = alpha * metrics->temperature_celsius +
                                (1.0f - alpha) * learning->avg_temperature;
    learning->avg_voltage = alpha * metrics->voltage_volts +
                           (1.0f - alpha) * learning->avg_voltage;

    // Adaptive threshold adjustment
    // If too many warnings, slightly increase tolerance
    if (learning->total_ticks > 100) {
        float warning_ratio = (float)learning->total_warnings / (float)learning->total_ticks;
        if (warning_ratio > 0.3f) {
            settings->temp_warning_threshold += 0.5f;
            settings->voltage_warning_low -= 0.05f;
        }
    }
}

void FaultLearning_Reset(FaultLearning* learning) {
    FaultLearning_Init(learning);
}

LearningStatistics FaultLearning_GetStatistics(const FaultLearning* learning) {
    LearningStatistics stats;
    stats.total_warnings = learning->total_warnings;
    stats.total_criticals = learning->total_criticals;
    stats.total_ticks = learning->total_ticks;
    stats.avg_temperature = learning->avg_temperature;
    stats.avg_voltage = learning->avg_voltage;
    return stats;
}
