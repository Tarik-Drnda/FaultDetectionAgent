#ifndef FAULT_LEARNING_SERVICE_H
#define FAULT_LEARNING_SERVICE_H

#include "../Domain/SystemMetrics.h"
#include "../Domain/FaultState.h"
#include "../Domain/SystemSettings.h"
#include <stdint.h>

typedef struct {
    uint32_t total_warnings;
    uint32_t total_criticals;
    uint32_t total_ticks;
    float avg_temperature;
    float avg_voltage;
} FaultLearning;

typedef struct {
    uint32_t total_warnings;
    uint32_t total_criticals;
    uint32_t total_ticks;
    float avg_temperature;
    float avg_voltage;
} LearningStatistics;

void FaultLearning_Init(FaultLearning* learning);

void FaultLearning_Update(
    FaultLearning* learning,
    const SystemMetrics* metrics,
    FaultState state,
    SystemSettings* settings
);

void FaultLearning_Reset(FaultLearning* learning);

LearningStatistics FaultLearning_GetStatistics(const FaultLearning* learning);

#endif /* FAULT_LEARNING_SERVICE_H */
