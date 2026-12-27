#include "common.h"
#include "m2c_macros.h"

/* Gives the renderer the array of all textures and their number; it keeps only the address. */
s32 I3dRender_setTextures(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x1C) = arg1;
    M2C_FIELD(arg0, s32 *, 0x20) = arg2;
    return 0;
}
