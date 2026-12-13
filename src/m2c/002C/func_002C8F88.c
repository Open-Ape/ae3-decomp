#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002C773C(void *, s32, f32);
M2C_UNK func_002C6108(void *);                            /* extern */

void func_002C8F88(void *arg0) {
    func_002C6108(arg0);
    func_002C773C(arg0, 0x03030303, 0.3f);
    M2C_FIELD(arg0, s32 *, 0x23C) = 0;
    M2C_FIELD(arg0, s32 *, 0x288) = 0xB;
    M2C_FIELD(arg0, f32 *, 0x258) = 4.0f;
    M2C_FIELD(arg0, f32 *, 0x25C) = -1.0f;
    M2C_FIELD(arg0, f32 *, 0x260) = 0.2f;
    M2C_FIELD(arg0, f32 *, 0x264) = 0.5f;
}
