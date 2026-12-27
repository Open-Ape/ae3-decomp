#include "common.h"
#include "m2c_macros.h"

int monkey_OutlawProcess_updateStep(void *, void *, void *, s32);

/* Runs one frame of the behaviour of the outlaw and forgets the hit that was noted for it. */
int monkey_OutlawProcess_update(void *arg0, s32 arg1) {
    int result = monkey_OutlawProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, arg1);

    M2C_FIELD(arg0, s8 *, 0x20) = 0;
    return result;
}
