/**
 * @file FaultClassificationService.h
 * @brief Classification with CONFIDENCE and EXPLANATIONS
 */
#ifndef FAULT_CLASSIFICATION_SERVICE_H
#define FAULT_CLASSIFICATION_SERVICE_H

#include <stdint.h>
#include "../Domain/FaultState.h"
#include "../Domain/SystemMetrics.h"
#include "../Domain/SystemSettings.h"
#include "../Runner/FaultTickResult.h"
#include "FaultLearningService.h"

/* Classification result */
typedef struct {
    FaultState state;
    uint8_t confidence;           /* 0-100 */
    DecisionReason reason;
    char explanation[MAX_EXPLANATION_LEN];

    /* Component contributions */
    uint8_t temp_severity;        /* 0=ok, 1=warning, 2=critical */
    uint8_t volt_severity;        /* 0=ok, 1=warning, 2=critical */
} ClassificationResult;

/* Classification service */
typedef struct {
    SystemSettings* settings;
    FaultLearningService* learning_service;

    /* State history for hysteresis */
    FaultState last_state;
    uint8_t state_hold_count;     /* How long in current state */

    /* Trend tracking */
    float prev_temp;
    float prev_volt;
    int8_t temp_trend;
    int8_t volt_trend;

} FaultClassificationService;

/* Initialize classification service */
void ClassificationService_Init(FaultClassificationService* service,
                                  SystemSettings* settings,
                                  FaultLearningService* learning);

/* Classify current metrics */
ClassificationResult ClassificationService_Classify(
    FaultClassificationService* service,
    const SystemMetrics* metrics);

/* Get confidence for a given state */
uint8_t ClassificationService_GetConfidence(
    FaultClassificationService* service,
    const SystemMetrics* metrics,
    FaultState proposed_state);

#endif /* FAULT_CLASSIFICATION_SERVICE_H */
