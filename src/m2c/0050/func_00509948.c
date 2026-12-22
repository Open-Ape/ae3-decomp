#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_0036C1F8();                            /* extern */
extern M2C_UNK D_006B01B8;

void func_00509948(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    func_0036C1F8(arg0);
    M2C_FIELD(var_s0, s32 *, 0x10) = 0;
    M2C_FIELD(var_s0, s32 *, 8) = -1;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B01B8;
    M2C_FIELD(var_s0, s32 *, 0xC) = -1;
    func_0035AB88(var_s0 + 0x80, NULL);
    return;
}
