#include "common.h"
#include "m2c_macros.h"

s32 func_002716BC();
M2C_UNK Octaword_fromText();
s32 func_003713F8();
extern s8 D_0063F934;
extern M2C_UNK D_006DBBF0;

void func_001E94D0(void) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_002716BC();
    Octaword_fromText(sp, &D_006DBBF0);
    D_0063F934 = func_003713F8(temp_s0, sp);
}
