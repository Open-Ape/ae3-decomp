#include "common.h"
#include "m2c_macros.h"

s128 *func_0041B800();                       /* extern */
M2C_UNK func_004D998C();             /* extern */
extern M2C_UNK D_006AFEC0;

s128 *func_0029BAD4(s32 arg0) {
    s128 *temp_v0;
    s128 *var_s0;
    s32 var_s1;

    var_s1 = arg0;
    temp_v0 = func_0041B800(0x18);
    M2C_FIELD(temp_v0, s32 *, 0xC) = var_s1;
    M2C_FIELD(temp_v0, s8 *, 4) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006AFEC0;
    var_s0 = temp_v0;
    M2C_FIELD(temp_v0, s8 *, 5) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    func_004D998C((u8 *)temp_v0 + 0x10, 0);
    M2C_FIELD(var_s0, s32 *, 0x14) = 0;
    return var_s0;
}
