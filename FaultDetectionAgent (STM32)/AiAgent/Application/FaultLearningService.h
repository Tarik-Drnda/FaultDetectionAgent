/**
 * @file FaultLearningService.h
 * @brief REAL Adaptive Learning Service
 *
 * IMPROVEMENTS:
 * - Actually learns baseline values from data
 * - Adjusts thresholds based on observed patterns
 * - Tracks statistics and variance
 * - Detects anomalies based on learned baseline
 */
#ifndef FAULT_LEARNING_SERVICE_H
#define FAULT_LEARNING_SERVICE_H

#include <stdint.h>
#include "../Domain/SystemSettings.h"
#include "../Domain/SystemMetrics.h"
#include "../Runner/FaultTickResult.h"

/* Circular buffer size for learning */
#define LEARNING_BUFFER_SIZE 50

/* Learning service state */
typedef struct {
    /* Configuration */
    SystemSettings* settings;

    /* Circular buffers for recent readings */
    float temp_buffer[LEARNING_BUFFER_SIZE];
    float volt_buffer[LEARNING_BUFFER_SIZE];
    uint8_t buffer_index;
    uint8_t buffer_full;

    /* Running statistics */
    float temp_sum;
    float temp_sum_sq;       /* For variance calculation */
    float volt_sum;
    float volt_sum_sq;
    uint32_t sample_count;

    /* Learned baselines */
    float baseline_temp;
    float baseline_volt;
    float temp_std_dev;
    float volt_std_dev;

    /* Learning state */
    uint8_t warmup_complete;
    uint32_t last_adjustment_tick;
    uint32_t adjustment_count;

    /* Anomaly detection */
    uint8_t consecutive_anomalies;

} FaultLearningService;

/* Initialize learning service */
void LearningService_Init(FaultLearningService* service, SystemSettings* settings);

/* Add new sample for learning */
void LearningService_AddSample(FaultLearningService* service,
                                const SystemMetrics* metrics,
                                uint32_t current_tick);

/* Check if value is anomaly based on learned baseline */
uint8_t LearningService_IsAnomaly(FaultLearningService* service,
                                   float temp, float voltage);

/* Perform threshold adjustment if needed */
uint8_t LearningService_TryAdjustThresholds(FaultLearningService* service,
                                             uint32_t current_tick);

/* Get learning statistics for reporting */
void LearningService_GetStats(FaultLearningService* service,
                               LearningStats* out_stats);

/* Reset learning (e.g., on user command) */
void LearningService_Reset(FaultLearningService* service);

/* Check if warmup is complete */
static inline uint8_t LearningService_IsWarmedUp(FaultLearningService* service) {
    return service->warmup_complete;
}

#endif /* FAULT_LEARNING_SERVICE_H */
