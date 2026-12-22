#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002C3A58();                         /* extern */
M2C_UNK func_002C3AE8();                         /* extern */

void func_002C3E4C(void *arg0) {
    func_002C3A58(M2C_FIELD(arg0, s32 *, 0x1C) | (M2C_FIELD(arg0, s32 *, 0x10) << 8) | ((M2C_FIELD(arg0, s32 *, 0x14) << 0x10) | (M2C_FIELD(arg0, s32 *, 0x20) * 0x10)) | (M2C_FIELD(arg0, s32 *, 0x18) << 0x18));
    func_002C3AE8(M2C_FIELD(arg0, s32 *, 8));
}
