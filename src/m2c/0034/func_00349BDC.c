#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00347F6C();
M2C_UNK Octaword_fromText();
s32 func_00362178();

void func_00349BDC(s32 arg0, const char *arg1, s32 arg2) {
    u8 sp[0x20];
    s32 sp20;

    Octaword_fromText(sp, arg1);
    sp20 = func_00362178(sp);
    func_00347F6C(&sp20, arg2);
}
