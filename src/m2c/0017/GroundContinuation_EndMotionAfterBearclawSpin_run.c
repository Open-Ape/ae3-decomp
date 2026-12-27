#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_setOptions(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
extern M2C_UNK D_00732080;

/* After the Bearclaw spin, reattaches the Bearclaw action to its machine and applies the motion end options immediately. */
void GroundContinuation_EndMotionAfterBearclawSpin_run(s32 arg0, s32 arg1, void *arg2) {
    s32 temp_a0;

    temp_a0 = arg2 + 0x340;
    M2C_FIELD(arg2, s32 *, 0x540) = temp_a0;
    M2C_FIELD(M2C_FIELD(arg2, void **, 0x340), M2C_UNK (**)(s32, s32), 0x34)(temp_a0, arg2 + 0x540);
    Puppet_setOptions(M2C_FIELD(M2C_FIELD(arg2, void **, 8), void **, 0x14), &D_00732080, 0, 1);
}
