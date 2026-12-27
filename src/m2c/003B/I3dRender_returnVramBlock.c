#include "common.h"
#include "m2c_macros.h"

/* Gives the record of a piece of texture memory back to the store; the texture in it counts as not loaded any more. */
s32 I3dRender_returnVramBlock(void *arg0, void *arg1) {
    s32 temp_t7;

    VramBlock_free(arg1);
    VramBlock_unlinkAll(arg1);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x70A0);
    M2C_FIELD(arg0, s32 *, 0x70A0) = (s32) (temp_t7 + 1);
    M2C_FIELD(((temp_t7 * 4) + arg0), void **, 0x689C) = arg1;
    return 0;
}
