#include "common.h"
#include "m2c_macros.h"

void *func_001D2144();
M2C_UNK Octaword_fromText();
s32 func_0038435C();

f32 func_003843F8(s32 arg0, M2C_UNK *arg1) {
    u8 sp[0x20];
    s32 temp_s1;

    temp_s1 = func_0038435C();
    Octaword_fromText(sp, arg1);
    return M2C_FIELD(func_001D2144(temp_s1, sp), f32 *, 0x40);
}
