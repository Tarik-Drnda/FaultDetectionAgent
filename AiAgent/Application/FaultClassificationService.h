#ifndef FAULT_CLASSIFICATION_SERVICE_H
#define FAULT_CLASSIFICATION_SERVICE_H

#include "../Domain/FaultState.h"
#include "../Domain/SystemMetrics.h"
#include "../Domain/SystemSettings.h"
#include <stdint.h>

typedef struct {
    FaultState previous_state;
    uint32_t warning_counter;
    uint32_t critical_counter;
    uint32_t recovery_counter;
} FaultClassifier;

void FaultClassifier_Init(FaultClassifier* classifier);

FaultState FaultClassifier_Classify(
    FaultClassifier* classifier,
    const SystemMetrics* metrics,
    const SystemSettings* settings
);

void FaultClassifier_Reset(FaultClassifier* classifier);

#endif /* FAULT_CLASSIFICATION_SERVICE_H */
