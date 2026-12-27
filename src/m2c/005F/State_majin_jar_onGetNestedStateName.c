#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_getPastStateName();

/* Name of an earlier inner state of the jar, by how many changes ago it was, or an empty name. */
s32 State_majin_jar_onGetNestedStateName(s32 arg0, void *arg1, s32 arg2) {
    EntityStateMachine_getPastStateName(arg0, M2C_FIELD(arg1, s32 *, 0x40), arg2);
    return arg0;
}
