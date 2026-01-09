/**
 * @file FaultTickResult.h
 * @brief Enhanced result structure with confidence, explanation, and learning stats
 *
 * IMPROVEMENTS:
 * - Confidence level (agent knows when it's uncertain)
 * - Decision explanation (why agent made this decision)
 * - Learning statistics (adaptive thresholds)
 * - Heartbeat support
 */
#ifndef FAULT_TICK_RESULT_H
#define FAULT_TICK_RESULT_H

#include <stdint.h>
#include "../Domain/FaultState.h"
#include "../Domain/SystemMetrics.h"
#include "../Domain/ActionFlags.h"

/* Maximum length for explanation string */
#define MAX_EXPLANATION_LEN 64

/* Confidence levels */
typedef enum {
    CONFIDENCE_HIGH = 100,      /* Agent is very sure */
    CONFIDENCE_MEDIUM = 70,     /* Agent is moderately sure */
    CONFIDENCE_LOW = 40,        /* Agent is uncertain */
    CONFIDENCE_VERY_LOW = 20    /* Agent needs more data */
} ConfidenceLevel;

/* Decision explanation codes */
typedef enum {
    REASON_NORMAL_READINGS = 0,
    REASON_TEMP_WARNING,
    REASON_TEMP_CRITICAL,
    REASON_VOLTAGE_WARNING,
    REASON_VOLTAGE_CRITICAL,
    REASON_BOTH_WARNING,
    REASON_BOTH_CRITICAL,
    REASON_TREND_RISING,
    REASON_TREND_FALLING,
    REASON_UNCERTAIN_STARTUP,
    REASON_UNCERTAIN_NOISY_DATA,
    REASON_LEARNING_ADJUSTMENT
} DecisionReason;

/* Learning statistics */
typedef struct {
    uint32_t total_samples;           /* Total readings processed */
    uint32_t threshold_adjustments;   /* How many times thresholds were adjusted */
    float learned_temp_baseline;      /* Learned normal temperature */
    float learned_volt_baseline;      /* Learned normal voltage */
    float temp_std_deviation;         /* Temperature variance */
    float volt_std_deviation;         /* Voltage variance */
    uint8_t learning_active;          /* Is learning currently active */
    uint8_t warmup_complete;          /* Has initial learning completed */
} LearningStats;

/* Enhanced tick result */
typedef struct {
    /* Basic info */
    uint32_t tick_number;
    FaultState current_state;
    FaultState previous_state;
    SystemMetrics metrics;
    ActionFlags actions;

    /* NEW: Confidence and explanation */
    uint8_t confidence_percent;       /* 0-100, how sure is the agent */
    DecisionReason decision_reason;   /* Why this decision was made */
    char explanation[MAX_EXPLANATION_LEN];  /* Human-readable explanation */

    /* NEW: Learning stats */
    LearningStats learning;

    /* NEW: Trend analysis */
    int8_t temp_trend;                /* -1=falling, 0=stable, +1=rising */
    int8_t volt_trend;                /* -1=falling, 0=stable, +1=rising */

    /* NEW: Heartbeat */
    uint32_t uptime_seconds;
    uint8_t heartbeat_seq;            /* Sequence number for connection monitoring */

} FaultTickResult;

/* Helper to get reason string */
static inline const char* GetReasonString(DecisionReason reason) {
    switch(reason) {
        case REASON_NORMAL_READINGS: return "All readings normal";
        case REASON_TEMP_WARNING: return "Temperature elevated";
        case REASON_TEMP_CRITICAL: return "Temperature critical!";
        case REASON_VOLTAGE_WARNING: return "Voltage outside range";
        case REASON_VOLTAGE_CRITICAL: return "Voltage critical!";
        case REASON_BOTH_WARNING: return "Multiple warnings";
        case REASON_BOTH_CRITICAL: return "Multiple critical!";
        case REASON_TREND_RISING: return "Rising trend detected";
        case REASON_TREND_FALLING: return "Falling trend detected";
        case REASON_UNCERTAIN_STARTUP: return "Warming up...";
        case REASON_UNCERTAIN_NOISY_DATA: return "Noisy readings";
        case REASON_LEARNING_ADJUSTMENT: return "Adjusting thresholds";
        default: return "Unknown";
    }
}

#endif /* FAULT_TICK_RESULT_H */
