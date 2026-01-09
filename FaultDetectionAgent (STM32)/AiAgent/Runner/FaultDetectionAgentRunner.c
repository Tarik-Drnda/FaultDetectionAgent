/**
 * @file FaultDetectionAgentRunner.c
 * @brief Implementation of the agent runner
 */
#include "FaultDetectionAgentRunner.h"
#include <string.h>

void FaultRunner_Init(FaultDetectionAgentRunner* runner,
                      ISystemMetricsProvider* metrics,
                      ISystemActuator* actuator) {
    memset(runner, 0, sizeof(FaultDetectionAgentRunner));

    /* Store interfaces */
    runner->metrics_provider = metrics;
    runner->actuator = actuator;

    /* Get default settings */
    runner->settings = SystemSettings_GetDefaults();

    /* Initialize services */
    LearningService_Init(&runner->learning, &runner->settings);
    ClassificationService_Init(&runner->classification, &runner->settings, &runner->learning);
}

FaultTickResult* FaultRunner_Step(FaultDetectionAgentRunner* runner) {
    FaultTickResult* result = &runner->last_result;

    /* Increment tick */
    runner->tick_count++;
    result->tick_number = runner->tick_count;

    /* ==================== SENSE ==================== */
    /* Read current metrics from sensors */
    result->metrics = ISystemMetricsProvider_ReadMetrics(runner->metrics_provider);

    /* ==================== LEARN (Part 1) ==================== */
    /* Add sample to learning buffer */
    LearningService_AddSample(&runner->learning, &result->metrics, runner->tick_count);

    /* Try to adjust thresholds based on learned data */
    if (LearningService_TryAdjustThresholds(&runner->learning, runner->tick_count)) {
        result->decision_reason = REASON_LEARNING_ADJUSTMENT;
    }

    /* Get learning stats for reporting */
    LearningService_GetStats(&runner->learning, &result->learning);

    /* ==================== THINK ==================== */
    /* Classify current state with confidence and explanation */
    ClassificationResult classification = ClassificationService_Classify(
        &runner->classification, &result->metrics);

    /* Store classification results */
    result->previous_state = result->current_state;
    result->current_state = classification.state;
    result->confidence_percent = classification.confidence;
    result->decision_reason = classification.reason;
    strncpy(result->explanation, classification.explanation, MAX_EXPLANATION_LEN - 1);

    /* Store trends */
    result->temp_trend = runner->classification.temp_trend;
    result->volt_trend = runner->classification.volt_trend;

    /* ==================== ACT ==================== */
    /* Determine and execute actions based on state */
    result->actions = ACTION_NONE;

    switch (result->current_state) {
        case FAULT_STATE_NORMAL:
            /* All clear - reset everything to normal */
            ISystemActuator_ResetSystem(runner->actuator);  /* DODAJ OVO */
            break;

        case FAULT_STATE_WARNING:
            /* Warning - signal warning */
            ISystemActuator_SignalWarning(runner->actuator);
            result->actions |= ACTION_SIGNAL_WARNING;
            break;

        case FAULT_STATE_CRITICAL:
            /* Critical - enter safe mode */
            ISystemActuator_SignalWarning(runner->actuator);
            ISystemActuator_EnterSafeMode(runner->actuator);
            result->actions |= ACTION_SIGNAL_WARNING | ACTION_ENTER_SAFE_MODE;
            break;
    }

    return result;
}

void FaultRunner_ResetLearning(FaultDetectionAgentRunner* runner) {
    LearningService_Reset(&runner->learning);
}

SystemSettings* FaultRunner_GetSettings(FaultDetectionAgentRunner* runner) {
    return &runner->settings;
}
