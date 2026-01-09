#ifndef FAULT_DETECTION_AGENT_RUNNER_H
#define FAULT_DETECTION_AGENT_RUNNER_H

#include "FaultTickResult.h"
#include "../Application/FaultClassificationService.h"
#include "../Application/FaultActionPolicy.h"
#include "../Application/FaultLearningService.h"
#include "../Domain/SystemSettings.h"
#include "../Infrastructure/Sensors/ISystemMetricsProvider.h"
#include "../Infrastructure/Actuators/ISystemActuator.h"
#include <stdbool.h>

typedef struct {
    // Infrastructure dependencies (injected)
    ISystemMetricsProvider* metrics_provider;
    ISystemActuator* actuator;

    // Application components
    FaultClassifier classifier;
    FaultLearning learning;

    // Configuration
    SystemSettings settings;

    // State
    uint32_t tick_counter;
    FaultState last_state;
} FaultDetectionAgentRunner;

// Initialize the agent runner
void FaultRunner_Init(
    FaultDetectionAgentRunner* runner,
    ISystemMetricsProvider* metrics_provider,
    ISystemActuator* actuator
);

// Execute one agent tick (Sense → Think → Act → Learn)
// Returns NULL if no work was done (invalid metrics)
FaultTickResult* FaultRunner_Step(FaultDetectionAgentRunner* runner);

// Reset learning statistics
void FaultRunner_ResetLearning(FaultDetectionAgentRunner* runner);

#endif /* FAULT_DETECTION_AGENT_RUNNER_H */
