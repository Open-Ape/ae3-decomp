#include "common.h"
#include "m2c_macros.h"

s32 DIntr();
M2C_UNK EIntr(void);
extern M2C_UNK D_00746EC0;

/* Sets how strong the reverb of a core is, 0 to 127, separately for left and right; nothing in the game calls it. */
s16 Sg2Reverb_setDepthLeftRight(s32 arg0, s16 arg1, s16 arg2) {
    s16 temp_s3;
    s32 temp_v0;
    void *temp_s0;

    temp_v0 = DIntr();
    temp_s0 = (arg0 * 6) + &D_00746EC0;
    temp_s3 = M2C_FIELD(temp_s0, s16 *, 0xC);
    M2C_FIELD(temp_s0, s16 *, 0xE) = arg2;
    M2C_FIELD(temp_s0, s16 *, 0xC) = arg1;
    if (temp_v0 != 0) {
        EIntr();
    }
    return temp_s3;
}
