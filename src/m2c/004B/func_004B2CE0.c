#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00181A00(s32, s32);                    /* extern */
M2C_UNK func_00182D50(s32, M2C_UNK);                /* extern */

void func_004B2CE0(void *arg0, s32 arg1) {
    func_00182D50(M2C_FIELD(arg0, s32 *, 4) + 0x90, 3);
    func_00181A00(M2C_FIELD(arg0, s32 *, 4) + 0x900, arg1);
}
