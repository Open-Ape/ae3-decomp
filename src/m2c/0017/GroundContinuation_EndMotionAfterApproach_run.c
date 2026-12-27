#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_setOptions(void *, M2C_UNK *, M2C_UNK, M2C_UNK);
extern M2C_UNK D_00732080;

/* When approach movement finishes, queues the motion end options for the puppet's first layer. */
void GroundContinuation_EndMotionAfterApproach_run(s32 arg0, s32 arg1, void *arg2) {
    Puppet_setOptions(M2C_FIELD(M2C_FIELD(arg2, void **, 8), void **, 0x14), &D_00732080, 0, 0);
}
