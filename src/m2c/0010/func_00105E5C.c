#include "common.h"
#include "m2c_macros.h"

s128 func_00105E18(s32);
M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);
s32 func_001C55D8();
M2C_UNK Octaword_fromText();

s128 func_00105E5C(s32 arg0, const char *key) {
    u8 sp[0x20];
    Octaword_fromText(sp, key);
    return func_00105E18(func_001C55D8(arg0, sp));
}
