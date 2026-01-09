/**
 * @file FaultLearningService.c
 * @brief Implementation of adaptive learning
 */
#include "FaultLearningService.h"
#include <string.h>
#include <math.h>

/* Helper: Calculate mean from circular buffer */
static float CalculateMean(float* buffer, uint8_t count) {
    if (count == 0) return 0.0f;

    float sum = 0.0f;
    for (uint8_t i = 0; i < count; i++) {
        sum += buffer[i];
    }
    return sum / count;
}

/* Helper: Calculate standard deviation */
static float CalculateStdDev(float* buffer, uint8_t count, float mean) {
    if (count < 2) return 0.0f;

    float sum_sq = 0.0f;
    for (uint8_t i = 0; i < count; i++) {
        float diff = buffer[i] - mean;
        sum_sq += diff * diff;
    }
    return sqrtf(sum_sq / (count - 1));
}

void LearningService_Init(FaultLearningService* service, SystemSettings* settings) {
    memset(service, 0, sizeof(FaultLearningService));
    service->settings = settings;

    /* Initial baseline from settings */
    service->baseline_temp = (settings->thresholds.temp_warning_high +
                              settings->thresholds.temp_warning_low) / 2.0f;
    service->baseline_volt = (settings->thresholds.volt_warning_high +
                              settings->thresholds.volt_warning_low) / 2.0f;
}

void LearningService_AddSample(FaultLearningService* service,
                                const SystemMetrics* metrics,
                                uint32_t current_tick) {
    /* Add to circular buffer */
    service->temp_buffer[service->buffer_index] = metrics->temperature_celsius;
    service->volt_buffer[service->buffer_index] = metrics->voltage_volts;

    service->buffer_index++;
    if (service->buffer_index >= LEARNING_BUFFER_SIZE) {
        service->buffer_index = 0;
        service->buffer_full = 1;
    }

    /* Update running statistics */
    service->temp_sum += metrics->temperature_celsius;
    service->temp_sum_sq += metrics->temperature_celsius * metrics->temperature_celsius;
    service->volt_sum += metrics->voltage_volts;
    service->volt_sum_sq += metrics->voltage_volts * metrics->voltage_volts;
    service->sample_count++;

    /* Check if warmup complete */
    if (!service->warmup_complete &&
        service->sample_count >= service->settings->adaptive.warmup_samples) {

        /* Calculate initial baseline from warmup data */
        uint8_t count = service->buffer_full ? LEARNING_BUFFER_SIZE : service->buffer_index;

        service->baseline_temp = CalculateMean(service->temp_buffer, count);
        service->baseline_volt = CalculateMean(service->volt_buffer, count);
        service->temp_std_dev = CalculateStdDev(service->temp_buffer, count, service->baseline_temp);
        service->volt_std_dev = CalculateStdDev(service->volt_buffer, count, service->baseline_volt);

        service->warmup_complete = 1;
    }
}

uint8_t LearningService_IsAnomaly(FaultLearningService* service,
                                   float temp, float voltage) {
    if (!service->warmup_complete) {
        return 0;  /* Can't detect anomalies during warmup */
    }

    /* Anomaly = more than 3 standard deviations from baseline */
    float temp_z = (service->temp_std_dev > 0.1f) ?
                   fabsf(temp - service->baseline_temp) / service->temp_std_dev : 0.0f;
    float volt_z = (service->volt_std_dev > 0.01f) ?
                   fabsf(voltage - service->baseline_volt) / service->volt_std_dev : 0.0f;

    if (temp_z > 3.0f || volt_z > 3.0f) {
        service->consecutive_anomalies++;
        return 1;
    }

    service->consecutive_anomalies = 0;
    return 0;
}

uint8_t LearningService_TryAdjustThresholds(FaultLearningService* service,
                                             uint32_t current_tick) {
    if (!service->settings->adaptive.enabled) return 0;
    if (!service->warmup_complete) return 0;

    /* Check if it's time to adjust */
    uint32_t ticks_since_last = current_tick - service->last_adjustment_tick;
    if (ticks_since_last < service->settings->adaptive.adjustment_interval) {
        return 0;
    }

    /* Recalculate baseline from recent data */
    uint8_t count = service->buffer_full ? LEARNING_BUFFER_SIZE : service->buffer_index;
    if (count < 10) return 0;  /* Need enough samples */

    float new_baseline_temp = CalculateMean(service->temp_buffer, count);
    float new_baseline_volt = CalculateMean(service->volt_buffer, count);
    float new_temp_std = CalculateStdDev(service->temp_buffer, count, new_baseline_temp);
    float new_volt_std = CalculateStdDev(service->volt_buffer, count, new_baseline_volt);

    /* Calculate adjustment amount */
    float lr = service->settings->adaptive.learning_rate;
    float max_adj = service->settings->adaptive.max_adjustment;

    float temp_adj = (new_baseline_temp - service->baseline_temp) * lr;
    float volt_adj = (new_baseline_volt - service->baseline_volt) * lr;

    /* Clamp adjustments */
    if (temp_adj > max_adj) temp_adj = max_adj;
    if (temp_adj < -max_adj) temp_adj = -max_adj;
    if (volt_adj > max_adj * 0.1f) volt_adj = max_adj * 0.1f;
    if (volt_adj < -max_adj * 0.1f) volt_adj = -max_adj * 0.1f;

    /* Apply adjustments if significant */
    uint8_t adjusted = 0;

    if (fabsf(temp_adj) > 0.5f) {
        service->settings->thresholds.temp_warning_high += temp_adj;
        service->settings->thresholds.temp_critical_high += temp_adj;
        service->baseline_temp = new_baseline_temp;
        service->temp_std_dev = new_temp_std;
        adjusted = 1;
    }

    if (fabsf(volt_adj) > 0.02f) {
        service->settings->thresholds.volt_warning_high += volt_adj;
        service->settings->thresholds.volt_warning_low += volt_adj;
        service->baseline_volt = new_baseline_volt;
        service->volt_std_dev = new_volt_std;
        adjusted = 1;
    }

    if (adjusted) {
        service->adjustment_count++;
        service->last_adjustment_tick = current_tick;
    }

    return adjusted;
}

void LearningService_GetStats(FaultLearningService* service, LearningStats* out_stats) {
    out_stats->total_samples = service->sample_count;
    out_stats->threshold_adjustments = service->adjustment_count;
    out_stats->learned_temp_baseline = service->baseline_temp;
    out_stats->learned_volt_baseline = service->baseline_volt;
    out_stats->temp_std_deviation = service->temp_std_dev;
    out_stats->volt_std_deviation = service->volt_std_dev;
    out_stats->learning_active = service->settings->adaptive.enabled;
    out_stats->warmup_complete = service->warmup_complete;
}

void LearningService_Reset(FaultLearningService* service) {
    SystemSettings* settings = service->settings;  /* Preserve settings pointer */
    memset(service, 0, sizeof(FaultLearningService));
    service->settings = settings;

    /* Reset baseline to default */
    service->baseline_temp = (settings->thresholds.temp_warning_high +
                              settings->thresholds.temp_warning_low) / 2.0f;
    service->baseline_volt = (settings->thresholds.volt_warning_high +
                              settings->thresholds.volt_warning_low) / 2.0f;
}
