#include "common.h"
#include "m2c_macros.h"

s32 func_003167B0(s32);                             /* extern */
M2C_UNK func_00562D08(void *, void *, void *, s32); /* extern */

void func_00562A6C(void *arg0, s32 arg1) {
    func_00562D08(arg0 + 8, arg0, arg0 + 0x10, ((func_003167B0(M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x20)) ^ 1) == 0) ? (arg1 | 2) : arg1);
}
