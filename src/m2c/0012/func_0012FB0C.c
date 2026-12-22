#include "common.h"
#include "m2c_macros.h"

M2C_UNK memcpy(s32, s32, M2C_UNK);           /* extern */

void func_0012FB0C(void *arg0, s32 arg1, s32 arg2) {
    memcpy(M2C_FIELD(arg0, s32 *, 0xC) + (arg1 << 8), arg2, 0x100);
}
