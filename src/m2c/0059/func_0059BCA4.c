#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00344FF8(s32, M2C_UNK);                /* extern */
M2C_UNK func_003452F8(s32, s128, M2C_UNK *, f32, f32); /* extern */
M2C_UNK func_00348C5C(s32, M2C_UNK);                /* extern */
M2C_UNK func_00349B2C(s32, M2C_UNK *);              /* extern */
M2C_UNK func_00349EC8(s32, M2C_UNK, f32);           /* extern */
extern M2C_UNK D_0070E9A0;
extern M2C_UNK func_0057F64C;

void func_0059BCA4(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x2C);
    temp_s1 = temp_s0 + 0x3D0;
    func_003452F8(temp_s0, M2C_FIELD(arg0, s128 *, 0x50), &func_0057F64C, -30.0f, 0.3f);
    func_00344FF8(temp_s0, 0);
    func_00349B2C(temp_s1, &D_0070E9A0);
    func_00349EC8(temp_s1, 0xB, 0.8f);
    func_00348C5C(temp_s1, 4);
}
