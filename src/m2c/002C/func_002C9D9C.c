#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002C6108();                      /* extern */
M2C_UNK func_002C773C(void *, s32, f32);            /* extern */
extern f32 D_00635488;
extern f32 D_006FB32C;
extern f32 D_006FB330;
extern f32 D_006FB32C;
extern f32 D_006FB330;

void func_002C9D9C(void *arg0) {

    M2C_FIELD(arg0, f32 *, 0x23C) = (f32) (M2C_FIELD(arg0, f32 *, 0x23C) + D_00635488);
    func_002C6108(arg0);
    func_002C773C(arg0, 0x03030303, 0.300000012f);
    if ((M2C_FIELD(arg0, f32 *, 0x258) < 0.0f) && (4.0f < M2C_FIELD(arg0, f32 *, 0x23C))) {
        M2C_FIELD(arg0, f32 *, 0x23C) = 0.0f;
        M2C_FIELD(arg0, s32 *, 0x294) = 0;
        M2C_FIELD(arg0, s32 *, 0x288) = 4;
    }
}
