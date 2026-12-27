#include "common.h"
#include "m2c_macros.h"

/* The slot writes a 32-byte name to arg0. It returns arg0 too, but its result is not used here. */
void *EntityState_getNestedStateName(void *arg0, void **arg1, s32 arg2) {
    M2C_FIELD(*arg1, void (**)(void *, void **, s32), 0x28)(arg0, arg1, arg2);
    return arg0;
}
