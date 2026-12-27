#include "common.h"
#include "m2c_macros.h"

M2C_UNK BgmTask_doNothing();
M2C_UNK Sg2Sequence_setParam(s32, s32, s32, s32);

/* Lets the volume of the music change slowly to a new value; the second number says how slowly. */
void BgmTask_fadeVolume(void *arg0, s32 arg1, s32 arg2) {
    BgmTask_doNothing();
    Sg2Sequence_setParam(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0xC), 0x10, arg1, arg2);
}
