#include "common.h"
#include "m2c_macros.h"

/* Switches on an additional step of the state, which then runs after each normal update; no caller was found. */
void EntityStateMachine_enableExtraStep(void **arg0) {
    M2C_FIELD(*arg0, s8 *, 4) = 1;
}
