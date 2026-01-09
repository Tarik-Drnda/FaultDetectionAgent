/**
 * @file FaultClassificationService.c
 * @brief Implementation of classification with confidence and explanations
 */
#include "FaultClassificationService.h"
#include <string.h>
#include <stdio.h>
#include <math.h>

/* Minimum ticks to hold a state (hysteresis) */
#define STATE_HOLD_MIN 3

void ClassificationService_Init(FaultClassificationService* service,
                                  SystemSettings* settings,
                                  FaultLearningService* learning) {
    memset(service, 0, sizeof(FaultClassificationService));
    service->settings = settings;
    service->learning_service = learning;
    service->last_state = FAULT_STATE_NORMAL;
}

/* Helper: Check temperature severity */
static uint8_t CheckTempSeverity(FaultClassificationService* service, float temp) {
    ThresholdConfig* t = &service->settings->thresholds;

    if (temp >= t->temp_critical_high || temp <= t->temp_critical_low) {
        return 2;  /* Critical */
    }
    if (temp >= t->temp_warning_high || temp <= t->temp_warning_low) {
        return 1;  /* Warning */
    }
    return 0;  /* Normal */
}

/* Helper: Check voltage severity */
static uint8_t CheckVoltSeverity(FaultClassificationService* service, float volt) {
    ThresholdConfig* t = &service->settings->thresholds;

    if (volt >= t->volt_critical_high || volt <= t->volt_critical_low) {
        return 2;  /* Critical */
    }
    if (volt >= t->volt_warning_high || volt <= t->volt_warning_low) {
        return 1;  /* Warning */
    }
    return 0;  /* Normal */
}

uint8_t ClassificationService_GetConfidence(
    FaultClassificationService* service,
    const SystemMetrics* metrics,
    FaultState proposed_state) {

    float temp = metrics->temperature_celsius;
    float volt = metrics->voltage_volts;
    ThresholdConfig* t = &service->settings->thresholds;

    /* Base confidence */
    uint8_t confidence = 100;

    /* Reduce confidence if near thresholds */
    float temp_dist_warn = fabsf(temp - t->temp_warning_high);
    float volt_dist_warn = fabsf(volt - t->volt_warning_high);

    if (temp_dist_warn < t->temp_hysteresis * 2) {
        confidence -= 20;  /* Near threshold = less confident */
    }
    if (volt_dist_warn < t->volt_hysteresis * 2) {
        confidence -= 15;
    }

    /* Reduce confidence if learning not complete */
    if (service->learning_service && !LearningService_IsWarmedUp(service->learning_service)) {
        confidence -= 30;  /* Still learning = uncertain */
    }

    /* Reduce confidence if state just changed */
    if (proposed_state != service->last_state && service->state_hold_count < STATE_HOLD_MIN) {
        confidence -= 15;
    }

    /* Reduce confidence if contradictory trends */
    if ((service->temp_trend > 0 && proposed_state == FAULT_STATE_NORMAL) ||
        (service->temp_trend < 0 && proposed_state == FAULT_STATE_CRITICAL)) {
        confidence -= 10;
    }

    /* Clamp to valid range */
    if (confidence < 10) confidence = 10;
    if (confidence > 100) confidence = 100;

    return confidence;
}

ClassificationResult ClassificationService_Classify(
    FaultClassificationService* service,
    const SystemMetrics* metrics) {

    ClassificationResult result;
    memset(&result, 0, sizeof(result));

    float temp = metrics->temperature_celsius;
    float volt = metrics->voltage_volts;

    /* Calculate severities */
    result.temp_severity = CheckTempSeverity(service, temp);
    result.volt_severity = CheckVoltSeverity(service, volt);

    /* Update trends */
    if (service->prev_temp > 0) {
        float temp_delta = temp - service->prev_temp;
        if (temp_delta > service->settings->trend_threshold) {
            service->temp_trend = 1;  /* Rising */
        } else if (temp_delta < -service->settings->trend_threshold) {
            service->temp_trend = -1;  /* Falling */
        } else {
            service->temp_trend = 0;  /* Stable */
        }
    }

    if (service->prev_volt > 0) {
        float volt_delta = volt - service->prev_volt;
        if (volt_delta > 0.05f) {
            service->volt_trend = 1;
        } else if (volt_delta < -0.05f) {
            service->volt_trend = -1;
        } else {
            service->volt_trend = 0;
        }
    }

    /* Determine state based on worst severity */
    FaultState new_state;
    DecisionReason reason;

    if (result.temp_severity == 2 || result.volt_severity == 2) {
        new_state = FAULT_STATE_CRITICAL;
        if (result.temp_severity == 2 && result.volt_severity == 2) {
            reason = REASON_BOTH_CRITICAL;
        } else if (result.temp_severity == 2) {
            reason = REASON_TEMP_CRITICAL;
        } else {
            reason = REASON_VOLTAGE_CRITICAL;
        }
    } else if (result.temp_severity == 1 || result.volt_severity == 1) {
        new_state = FAULT_STATE_WARNING;
        if (result.temp_severity == 1 && result.volt_severity == 1) {
            reason = REASON_BOTH_WARNING;
        } else if (result.temp_severity == 1) {
            reason = REASON_TEMP_WARNING;
        } else {
            reason = REASON_VOLTAGE_WARNING;
        }
    } else {
        new_state = FAULT_STATE_NORMAL;
        reason = REASON_NORMAL_READINGS;
    }

    /* Apply hysteresis - don't change state too quickly */
    if (new_state != service->last_state) {
        service->state_hold_count++;
        if (service->state_hold_count < STATE_HOLD_MIN) {
            /* Not enough consecutive readings, keep old state */
            new_state = service->last_state;
        } else {
            /* State change confirmed */
            service->state_hold_count = 0;
            service->last_state = new_state;
        }
    } else {
        service->state_hold_count = 0;
    }

    /* Check if still warming up */
    if (service->learning_service && !LearningService_IsWarmedUp(service->learning_service)) {
        reason = REASON_UNCERTAIN_STARTUP;
    }

    /* Consider trends in explanation */
    if (reason == REASON_NORMAL_READINGS && service->temp_trend > 0) {
        reason = REASON_TREND_RISING;
    }

    /* Set result */
    result.state = new_state;
    result.reason = reason;
    result.confidence = ClassificationService_GetConfidence(service, metrics, new_state);

    /* Generate explanation string */
    snprintf(result.explanation, MAX_EXPLANATION_LEN, "%s (T:%.1fC V:%.2fV)",
             GetReasonString(reason), temp, volt);

    /* Store for next iteration */
    service->prev_temp = temp;
    service->prev_volt = volt;

    return result;
}
