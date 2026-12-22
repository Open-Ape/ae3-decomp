#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_0035C378(s32, s32);                    /* extern */
s32 func_00362178(M2C_UNK *);                       /* extern */
s32 func_003704E8(s32);                             /* extern */
extern u8 D_0069820C;
extern s32 D_00698210;
extern u8 D_00698214;
extern M2C_UNK D_007153F0;

void func_0036B9A0(void) {
    u8 sp[0x20];
    if (D_0069820C != D_00698214) {
        func_0035AB88(sp, &D_007153F0);
        func_0035C378(func_003704E8(func_00362178(sp)), D_00698210);
        D_00698214 = D_0069820C;
        D_00698210 = (D_00698210 - 0x10) & 0x7F;
    }
}
