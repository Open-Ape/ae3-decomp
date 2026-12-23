#include "common.h"
#include "m2c_macros.h"

s32 func_00362178(void *);
s32 func_0037052C(s32);

void func_0039FCE4(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 0x20) == 0) || !(func_0037052C(M2C_FIELD(arg0, s32 *, 0x24)) & 0xFF)) {
        M2C_FIELD(arg0, s32 *, 0x24) = func_00362178(arg0);
    }
}
