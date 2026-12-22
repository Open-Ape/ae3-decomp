#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF084();             /* extern */
s32 func_003705AC();                                /* extern */
M2C_UNK func_00626F40();                  /* extern */
extern M2C_UNK D_006AD6F8;
extern M2C_UNK D_006AD780;

void func_001F0BD0(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    func_001EF084(var_s0, func_003705AC());
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006AD780;
    func_00626F40((u8 *)var_s0 + 0x14);
    M2C_FIELD(var_s0, s32 *, 0x18) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x20) = 0x64;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006AD6F8;
    M2C_FIELD(var_s0, s32 *, 0x24) = 0x64;
    return;
}
