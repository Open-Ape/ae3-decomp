#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003622A8(s32, M2C_UNK);                /* extern */
s32 func_0037052C(s32);                             /* extern */

void func_0010D8B8(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 0x78) != 1) && (func_0037052C(M2C_FIELD(arg0, s32 *, 0x70)) & 0xFF)) {
        func_003622A8(M2C_FIELD(arg0, s32 *, 0x70), 1);
    }
}
