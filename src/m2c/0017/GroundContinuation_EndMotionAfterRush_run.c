#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_setOptions(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
extern M2C_UNK D_00732080;

/* Applies the motion end options immediately to the puppet's first layer when the rush finishes. */
void GroundContinuation_EndMotionAfterRush_run(s32 arg0, s32 arg1, void *arg2) {
    Puppet_setOptions(M2C_FIELD(M2C_FIELD(arg2, void **, 8), void **, 0x14), &D_00732080, 0, 1);
}
