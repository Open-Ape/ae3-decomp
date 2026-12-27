#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s32 monkey_DanceWaitProcess_updateStep(void *arg0, void *arg1, s32 *arg2, s32 arg3);

/* Runs the current step of the waiting monkey each frame, or nothing at all if one of its two path sequences is missing. */
s32 monkey_DanceWaitProcess_update(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, s32 *, 0x18) != 0) {
        if (M2C_FIELD(arg0, s32 *, 0x1C) != 0) {
            return monkey_DanceWaitProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, arg1);
        }
        return 0;
    }
    return 0;
}
