#include "common.h"
#include "m2c_macros.h"

M2C_UNK BgmTask_doNothing();
M2C_UNK Sg2Sequence_setParam(s32, s32, s32, s32);

/* Sets any parameter of the playing sequence by its command number. */
void BgmTask_setParam(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    BgmTask_doNothing();
    Sg2Sequence_setParam(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0xC), arg1, arg2, arg3);
}
