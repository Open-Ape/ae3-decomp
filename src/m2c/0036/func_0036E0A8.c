#include "common.h"
#include "m2c_macros.h"

M2C_UNK memcpy(M2C_UNK *, u32, M2C_UNK **);         /* extern */
extern M2C_UNK D_00698248;
extern s32 D_00744DB0;

/* BODY */
void func_0036E0A8(u32 arg0) {
    D_00744DB0++;
    memcpy((M2C_UNK *)((u8 (*)[0x30])&D_00698248)[D_00744DB0], arg0, (M2C_UNK **)0x20);
    ((u8 (*)[0x30])&D_00698248)[D_00744DB0][0x1F] = 0;
}
