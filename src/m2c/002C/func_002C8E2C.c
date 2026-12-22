#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002C61F8();                      /* extern */
M2C_UNK func_002C773C(void *, s32, f32);            /* extern */

void func_002C8E2C(void *arg0) {

    func_002C61F8(arg0);
    func_002C773C(arg0, 0x03030303, 0.300000012f);
    M2C_FIELD(arg0, s32 *, 0x23C) = 0;
    M2C_FIELD(arg0, s32 *, 0x288) = 8;
    M2C_FIELD(arg0, f32 *, 0x248) = (f32) 5.0f;
}
