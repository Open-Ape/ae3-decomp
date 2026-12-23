#include "common.h"
#include "m2c_macros.h"

s32 func_002716BC();
M2C_UNK Octaword_fromText();
s32 func_003713F8();

s32 func_0038864C(s32 arg0) {
    u8 sp[0x20];
    s32 temp_s1;

    temp_s1 = func_002716BC();
    Octaword_fromText(sp, arg0);
    return (func_003713F8(temp_s1, sp) & 0xFF) ^ 1;
}
