#include "common.h"
#include "m2c_macros.h"

/* Name of the current state, or an empty name while it is being left; objects compare it and print it as debug text. */
void *EntityStateMachine_getStateName(void *arg0, void **arg1) {
    s128 var_t7;
    void *temp_t6;

    temp_t6 = M2C_FIELD(*arg1, void **, 0x14);
    if (M2C_FIELD(temp_t6, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(temp_t6, s128 *, 0x20);
        var_t7 = M2C_FIELD(temp_t6, s128 *, 0x30);
    } else {
        var_t7 = (s128)0;
        M2C_FIELD(arg0, s128 *, 0) = var_t7;
    }
    M2C_FIELD(arg0, s128 *, 0x10) = var_t7;
    return arg0;
}
