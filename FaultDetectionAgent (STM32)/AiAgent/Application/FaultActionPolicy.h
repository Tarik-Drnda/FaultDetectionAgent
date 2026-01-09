#ifndef FAULT_ACTION_POLICY_H
#define FAULT_ACTION_POLICY_H

#include "../Domain/FaultState.h"
#include "../Domain/ActionFlags.h"

ActionFlags FaultActionPolicy_DetermineActions(FaultState state);

#endif /* FAULT_ACTION_POLICY_H */
