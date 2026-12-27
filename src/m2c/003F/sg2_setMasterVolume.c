#include "common.h"
#include "m2c_macros.h"

s32 DIntr();
M2C_UNK EIntr();
s32 Sg2Iop_queueCommand();
extern s32 (*D_0072C610)(void *, s32, s32, s32);
extern M2C_UNK (*D_00746E40)();
extern s32 D_00746EC0[];

/* Sets the total volume of one core of the sound chip, left and right, 0 to 0x3FFF. */
void sg2_setMasterVolume(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s3;

    temp_s3 = DIntr();
    D_00746EC0[arg0 * 6] = arg1;
    Sg2Iop_queueCommand(6, arg0, arg1, arg2);
    if (temp_s3 != 0) {
        EIntr();
    }
}
