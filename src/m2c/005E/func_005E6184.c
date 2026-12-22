#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944();                         /* extern */
M2C_UNK func_0037D6B8();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006B56B8;

void func_005E6184(M2C_UNK **arg0) {
    M2C_UNK **var_s0;
    s32 temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B56B8;
    var_s0 = arg0;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x12C);
    if (temp_t6 == 0) {
        goto block_2;
    }
    func_0020B944(temp_t6);
block_2:
    func_0037D6B8((u8 *)var_s0 + 0x1D0);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
