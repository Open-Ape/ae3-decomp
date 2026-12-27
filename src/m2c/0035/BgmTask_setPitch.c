#include "common.h"
#include "m2c_macros.h"

M2C_UNK BgmTask_doNothing();
M2C_UNK Sg2Sequence_setParam();

/* Changes the pitch of the whole piece; probably 4096 is normal as for the sound effects. */
void BgmTask_setPitch(void *arg0, s32 arg1) {
    BgmTask_doNothing(arg0);
    Sg2Sequence_setParam(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0xC), 0x80, arg1, 0);
}
