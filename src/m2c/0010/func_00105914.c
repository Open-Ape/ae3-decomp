#include "common.h"
#include "m2c_macros.h"

s32 func_00105820();
M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);
s32 func_001C5D38();
M2C_UNK Octaword_fromText();
extern s32 D_0063023C;

s32 func_00105914(M2C_UNK *arg0, s32 arg1) {
    u8 sp[0x20];
    Octaword_fromText(sp, arg0);
    return func_00105820(func_001C5D38(D_0063023C, sp) + (arg1 * 0x50));
}
