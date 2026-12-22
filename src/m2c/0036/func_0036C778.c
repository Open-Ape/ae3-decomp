#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00101584(s32, s32);                    /* extern */
s32 func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);       /* extern */
extern s32 D_0069821C;
extern M2C_UNK D_007154E8;
extern M2C_UNK D_00715528;

void func_0036C778(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;

    temp_a1 = arg1 * arg2;
    if (temp_a1 != 0x8000) {
        func_00101584(temp_a1, temp_a1);
        return;
    }
    D_0069821C = func_0036EDAC(0x8000, &D_00715528, &D_007154E8);
}
