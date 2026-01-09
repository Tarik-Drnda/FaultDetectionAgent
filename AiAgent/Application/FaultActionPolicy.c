#include "FaultActionPolicy.h"

ActionFlags FaultActionPolicy_DetermineActions(FaultState state) {
    switch (state) {
        case FAULT_STATE_NORMAL:
            return ACTION_NONE;

        case FAULT_STATE_WARNING:
            return ACTION_SIGNAL_WARNING | ACTION_LOG_EVENT;

        case FAULT_STATE_CRITICAL:
            return ACTION_ENTER_SAFE_MODE |
                   ACTION_RESET_ALLOWED |
                   ACTION_LOG_EVENT;

        default:
            return ACTION_NONE;
    }
}
