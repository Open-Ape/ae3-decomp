#include "common.h"
#include "m2c_macros.h"

M2C_UNK monkeyBody_findTriangle(void *, s32);
s32 monkey_MeleeProcess_updateStep(s32, void *, s32, s32);

/* Runs the current step of a melee attack; at the end it notes where the monkey stands now and that it no longer
 * attacks. */
s32 monkey_MeleeProcess_update(void *arg0, s32 arg1) {
    s32 temp_t7;
    s32 temp_v0;

    temp_v0 = monkey_MeleeProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, arg1);
    if (temp_v0 != 0) {
        temp_t7 = M2C_FIELD(arg0, s32 *, 0x8C);
        if (temp_t7 != 0) {
            monkeyBody_findTriangle(M2C_FIELD(arg0, void **, 4), temp_t7);
        }
        M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x52) = 0;
    }
    return temp_v0;
}
