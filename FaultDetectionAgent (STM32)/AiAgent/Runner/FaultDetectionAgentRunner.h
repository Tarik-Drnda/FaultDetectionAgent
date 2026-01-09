/**
 * @file FaultDetectionAgentRunner.h
 * @brief Main agent runner - orchestrates Sense/Think/Act/Learn cycle
 */
#ifndef FAULT_DETECTION_AGENT_RUNNER_H
#define FAULT_DETECTION_AGENT_RUNNER_H

#include <stdint.h>
#include "../Domain/SystemSettings.h"
#include "../Application/FaultClassificationService.h"
#include "../Application/FaultLearningService.h"
#include "../Infrastructure/Sensors/ISystemMetricsProvider.h"
#include "../Infrastructure/Actuators/ISystemActuator.h"
#include "FaultTickResult.h"

/* Agent runner state */
typedef struct {
    /* Services */
    FaultClassificationService classification;
    FaultLearningService learning;

    /* Interfaces */
    ISystemMetricsProvider* metrics_provider;
    ISystemActuator* actuator;

    /* Settings */
    SystemSettings settings;

    /* State */
    uint32_t tick_count;
    FaultTickResult last_result;

} FaultDetectionAgentRunner;

/* Initialize the agent runner */
void FaultRunner_Init(FaultDetectionAgentRunner* runner,
                      ISystemMetricsProvider* metrics,
                      ISystemActuator* actuator);

/* Execute one tick of the agent (Sense → Think → Act → Learn) */
FaultTickResult* FaultRunner_Step(FaultDetectionAgentRunner* runner);

/* Reset learning data */
void FaultRunner_ResetLearning(FaultDetectionAgentRunner* runner);

/* Get current settings */
SystemSettings* FaultRunner_GetSettings(FaultDetectionAgentRunner* runner);

#endif /* FAULT_DETECTION_AGENT_RUNNER_H */
