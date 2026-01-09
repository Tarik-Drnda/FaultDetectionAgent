/**
 * @file SystemSettings.h
 * @brief System settings with ADAPTIVE thresholds
 *
 * IMPROVEMENTS:
 * - Adaptive thresholds that learn from data
 * - Separate warning and critical thresholds
 * - Hysteresis to prevent oscillation
 */
#ifndef SYSTEM_SETTINGS_H
#define SYSTEM_SETTINGS_H

#include <stdint.h>

/* Threshold configuration */
typedef struct {
    /* Temperature thresholds (Celsius) */
    float temp_warning_high;      /* Above this = WARNING */
    float temp_critical_high;     /* Above this = CRITICAL */
    float temp_warning_low;       /* Below this = WARNING (too cold) */
    float temp_critical_low;      /* Below this = CRITICAL */

    /* Voltage thresholds (Volts) */
    float volt_warning_high;      /* Above this = WARNING (overvoltage) */
    float volt_critical_high;     /* Above this = CRITICAL */
    float volt_warning_low;       /* Below this = WARNING (undervoltage) */
    float volt_critical_low;      /* Below this = CRITICAL */

    /* Hysteresis values (prevents oscillation) */
    float temp_hysteresis;        /* Must change by this much to change state */
    float volt_hysteresis;

} ThresholdConfig;

/* Adaptive learning configuration */
typedef struct {
    uint8_t enabled;              /* Is adaptive learning enabled */
    uint16_t warmup_samples;      /* Samples needed before learning starts */
    uint16_t adjustment_interval; /* Ticks between threshold adjustments */
    float learning_rate;          /* How fast to adjust (0.0-1.0) */
    float max_adjustment;         /* Maximum adjustment per interval */
    float confidence_threshold;   /* Min confidence to make adjustment */
} AdaptiveConfig;

/* Complete system settings */
typedef struct {
    ThresholdConfig thresholds;
    AdaptiveConfig adaptive;

    /* Timing */
    uint32_t tick_interval_ms;    /* How often agent runs */
    uint32_t heartbeat_interval;  /* Heartbeat every N ticks */

    /* Trend detection */
    uint8_t trend_window_size;    /* Samples for trend analysis */
    float trend_threshold;        /* Change needed to detect trend */

} SystemSettings;

/* Default settings factory */
static inline SystemSettings SystemSettings_GetDefaults(void) {
    SystemSettings s;

    /* Temperature thresholds - typical for MCU */
    s.thresholds.temp_warning_high = 45.0f;
    s.thresholds.temp_critical_high = 60.0f;
    s.thresholds.temp_warning_low = 10.0f;
    s.thresholds.temp_critical_low = 0.0f;

    /* Voltage thresholds - 3.3V system */
    s.thresholds.volt_warning_high = 3.5f;
    s.thresholds.volt_critical_high = 3.6f;
    s.thresholds.volt_warning_low = 3.0f;
    s.thresholds.volt_critical_low = 2.8f;

    /* Hysteresis */
    s.thresholds.temp_hysteresis = 2.0f;
    s.thresholds.volt_hysteresis = 0.1f;

    /* Adaptive learning - ENABLED by default */
    s.adaptive.enabled = 1;
    s.adaptive.warmup_samples = 20;        /* Learn baseline in first 20 samples */
    s.adaptive.adjustment_interval = 100;  /* Adjust every 100 ticks */
    s.adaptive.learning_rate = 0.1f;       /* 10% adjustment rate */
    s.adaptive.max_adjustment = 5.0f;      /* Max 5 degree/0.1V adjustment */
    s.adaptive.confidence_threshold = 70;  /* Need 70% confidence to adjust */

    /* Timing */
    s.tick_interval_ms = 500;
    s.heartbeat_interval = 10;  /* Heartbeat every 5 seconds (10 * 500ms) */

    /* Trend detection */
    s.trend_window_size = 10;
    s.trend_threshold = 0.5f;

    return s;
}

#endif /* SYSTEM_SETTINGS_H */
