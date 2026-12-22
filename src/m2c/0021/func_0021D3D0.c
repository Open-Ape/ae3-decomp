#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0021AF94();                         /* extern */

void func_0021D3D0(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    func_0021AF94((u8 *)arg0 + 0x18);
    M2C_FIELD(var_s0, s32 *, 0) = 0;
    M2C_FIELD(var_s0, s32 *, 0xC) = -1;
    M2C_FIELD(var_s0, s32 *, 4) = 0;
    M2C_FIELD(var_s0, s32 *, 0x10) = 0;
    return;
}
