#ifndef SYSTEM_METRICS_H
#define SYSTEM_METRICS_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    float temperature_celsius;
    float voltage_volts;
    uint32_t watchdog_resets;
    uint32_t task_exec_time_ms;
    uint32_t timestamp_ms;
    bool is_valid;
} SystemMetrics;

#endif /* SYSTEM_METRICS_H */
