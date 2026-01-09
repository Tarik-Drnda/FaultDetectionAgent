#ifndef FAULT_TICK_RESULT_H
#define FAULT_TICK_RESULT_H

#include "../Domain/FaultState.h"
#include "../Domain/SystemMetrics.h"
#include "../Domain/ActionFlags.h"
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    FaultState current_state;
    FaultState previous_state;
    SystemMetrics metrics;
    ActionFlags actions;
    uint32_t tick_number;
    bool state_changed;
} FaultTickResult;

#endif /* FAULT_TICK_RESULT_H */
