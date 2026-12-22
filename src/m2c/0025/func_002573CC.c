#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00256CA8();                            /* extern */
M2C_UNK func_0038C16C();                         /* extern */
extern M2C_UNK D_006AF3E0;

void func_002573CC(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    func_00256CA8(arg0);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006AF3E0;
    func_0038C16C(var_s0 + 0x30);
    M2C_FIELD(var_s0, s32 *, 0xB0) = 0;
    M2C_FIELD(var_s0, s32 *, 0xB4) = 0;
    return;
}
