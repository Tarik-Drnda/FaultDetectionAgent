#include "FaultDetectionAgentRunner.h"
#include <stddef.h>

// Static buffer for tick result (to avoid dynamic allocation)
static FaultTickResult g_tick_result;

// Helper function to execute actions
static void ExecuteActions(ISystemActuator* actuator, ActionFlags actions) {
    if (actions & ACTION_SIGNAL_WARNING) {
        ISystemActuator_SignalWarning(actuator);
    }

    if (actions & ACTION_ENTER_SAFE_MODE) {
        ISystemActuator_EnterSafeMode(actuator);
    }

    // Note: RESET_ALLOWED is just a flag
    // Host layer decides whether to actually reset
}

void FaultRunner_Init(
    FaultDetectionAgentRunner* runner,
    ISystemMetricsProvider* metrics_provider,
    ISystemActuator* actuator
) {
    runner->metrics_provider = metrics_provider;
    runner->actuator = actuator;
    runner->tick_counter = 0;
    runner->last_state = FAULT_STATE_NORMAL;

    // Initialize components
    SystemSettings_Init(&runner->settings);
    FaultClassifier_Init(&runner->classifier);
    FaultLearning_Init(&runner->learning);
}

FaultTickResult* FaultRunner_Step(FaultDetectionAgentRunner* runner) {
    runner->tick_counter++;

    // ========================================
    // SENSE - Read system metrics
    // ========================================
    SystemMetrics metrics = ISystemMetricsProvider_ReadMetrics(
        runner->metrics_provider
    );

    if (!metrics.is_valid) {
        // No-work tick - invalid metrics
        return NULL;
    }

    // ========================================
    // THINK - Classify current state
    // ========================================
    FaultState current_state = FaultClassifier_Classify(
        &runner->classifier,
        &metrics,
        &runner->settings
    );

    // ========================================
    // ACT - Determine and execute actions
    // ========================================
    ActionFlags actions = FaultActionPolicy_DetermineActions(current_state);
    ExecuteActions(runner->actuator, actions);

    // ========================================
    // LEARN - Update learning component
    // ========================================
    FaultLearning_Update(
        &runner->learning,
        &metrics,
        current_state,
        &runner->settings
    );

    // ========================================
    // Prepare result
    // ========================================
    g_tick_result.current_state = current_state;
    g_tick_result.previous_state = runner->last_state;
    g_tick_result.metrics = metrics;
    g_tick_result.actions = actions;
    g_tick_result.tick_number = runner->tick_counter;
    g_tick_result.state_changed = (current_state != runner->last_state);

    runner->last_state = current_state;

    return &g_tick_result;
}

void FaultRunner_ResetLearning(FaultDetectionAgentRunner* runner) {
    FaultLearning_Reset(&runner->learning);
    FaultClassifier_Reset(&runner->classifier);
}
