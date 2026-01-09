#ifndef I_SYSTEM_ACTUATOR_H
#define I_SYSTEM_ACTUATOR_H

// Interface for system actuators (LED, GPIO, etc.)
typedef struct ISystemActuator ISystemActuator;

struct ISystemActuator {
    void (*EnterSafeMode)(void* instance);
    void (*SignalWarning)(void* instance);
    void (*ResetSystem)(void* instance);
    void* instance;
};

// Helper functions
static inline void ISystemActuator_EnterSafeMode(ISystemActuator* actuator) {
    actuator->EnterSafeMode(actuator->instance);
}

static inline void ISystemActuator_SignalWarning(ISystemActuator* actuator) {
    actuator->SignalWarning(actuator->instance);
}

static inline void ISystemActuator_ResetSystem(ISystemActuator* actuator) {
    actuator->ResetSystem(actuator->instance);
}

#endif /* I_SYSTEM_ACTUATOR_H */
