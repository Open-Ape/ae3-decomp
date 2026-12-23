#include "common.h"
#include "m2c_macros.h"

s32 func_002716BC();
M2C_UNK Octaword_fromText();
s32 func_003713F8();
extern s32 D_00649DC8;
extern M2C_UNK D_006EE100;

void func_00283EA8(void) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_002716BC();
    Octaword_fromText(sp, &D_006EE100);
    if (func_003713F8(temp_s0, sp) & 0xFF) {
        D_00649DC8 = 1;
    } else {
        D_00649DC8 = 0;
    }
}
