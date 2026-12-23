#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK func_0036D6F4();

void func_003607CC(s32 arg0, const char *arg1) {
    u8 sp[0x20];
    Octaword_fromText(sp, arg1);
    func_0036D6F4(arg0 + 8, sp);
}
