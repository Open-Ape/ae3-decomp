#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_setOptions(s32, s128 *, M2C_UNK, M2C_UNK);
extern s128 D_00732080;

/* Applies the motion end options immediately when the Bearclaw action launched after a jump finishes. */
void GroundContinuation_EndMotionAfterBearclaw_run(s32 arg0, s32 arg1, void *arg2) {
    Puppet_setOptions(M2C_FIELD(M2C_FIELD(arg2, void **, 8), s32 *, 0x14), &D_00732080, 0, 1);
}
