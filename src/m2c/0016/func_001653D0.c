#include "common.h"
#include "m2c_macros.h"

extern s32 **D_0063D570;

void func_001653D0(u16 *arg0) {
    if (func_001651E4(arg0) != 0) {
        M2C_FIELD(func_00164C7C(D_0063D570, *arg0), s8 *, 0x13D) = 1;
    }
}
