#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036C1F8();                            /* extern */
extern M2C_UNK D_006AF470;

void func_0050D878(void *arg0) {
    u8 scratch[16];
    void *var_s0;

    var_s0 = arg0;
    func_0036C1F8(arg0);
    M2C_FIELD(var_s0, s32 *, 0x50) = 0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006AF470;
    M2C_FIELD(var_s0, s32 *, 0x54) = 0;
    M2C_FIELD(var_s0, s32 *, 0x58) = 0;
    return;
}
