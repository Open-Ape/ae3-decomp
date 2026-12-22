#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800();                    /* extern */
M2C_UNK func_005B952C();  /* extern */

void func_0036A69C(void *arg0) {
    u8 sp[0x10];
    M2C_UNK *temp_v0;

    temp_v0 = func_0041B800(0x34);
    func_005B952C(temp_v0, sp, 0);
    M2C_FIELD(temp_v0, s32 *, 0x28) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
}
