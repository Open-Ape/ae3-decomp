#include "common.h"
#include "m2c_macros.h"

s128 *func_0041B800();                       /* extern */
M2C_UNK func_005AFF24();                      /* extern */
extern u8 D_00635501;
extern u8 D_00697231;
extern u8 D_00697232;
extern s8 D_00697234;
extern s128 *D_00697238;

void func_00346C74(void) {
    s128 *temp_v0;
    s128 *var_s0;
    u8 pad[16];

    temp_v0 = func_0041B800(0x18);
    M2C_FIELD(temp_v0, s32 *, 0) = 0;
    var_s0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    M2C_FIELD(temp_v0, s8 *, 8) = 0;
    M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
    func_005AFF24(temp_v0);
    D_00697238 = var_s0;
    if (D_00697232 != 0) {
        goto block_2;
    }
    D_00697232 = 1;
    D_00697231 = D_00635501;
block_2:
    D_00697234 = 0;
    return;
}
