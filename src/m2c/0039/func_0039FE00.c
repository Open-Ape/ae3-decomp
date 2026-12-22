#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00362730(s32, s32);                    /* extern */
s32 func_0037052C(s32);                             /* extern */

void func_0039FE00(void *arg0, s32 arg1) {
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x24)) & 0xFF) {
        func_00362730(M2C_FIELD(arg0, s32 *, 0x24), arg1);
    }
}
