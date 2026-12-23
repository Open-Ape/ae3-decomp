#include "common.h"
#include "m2c_macros.h"

M2C_UNK Timer_advance(s32, f32);

void func_005F24E4(s32 arg0) {
    Timer_advance(arg0 + 8, 1.0f);
    Timer_advance(arg0 + 0xC, 1.0f);
}
