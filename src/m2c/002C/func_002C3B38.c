#include "common.h"
#include "m2c_macros.h"

s32 func_002716BC();
M2C_UNK Octaword_fromText();
M2C_UNK func_003713F8();
extern M2C_UNK D_006FA190;

s32 func_002C3B38(void) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_002716BC();
    Octaword_fromText(sp, &D_006FA190);
    return func_003713F8(temp_s0, sp);
}
