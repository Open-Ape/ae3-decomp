#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0027F8B4();                 /* extern */
s32 func_00281870();                                /* extern */
s32 func_0028197C();                  /* extern */
s32 func_0028A31C();                                /* extern */
M2C_UNK func_0028A7E8();           /* extern */
M2C_UNK func_0036EDE8();                         /* extern */
extern M2C_UNK D_0073FE20;

void func_005330CC(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0x24) == 0) {
        goto block_3;
    }
    if (M2C_FIELD(arg0, s32 *, 0x28) == 0) {
        goto block_3;
    }
    func_0027F8B4(func_0028197C(func_00281870(), &D_0073FE20), var_s0 + 0x30);
    func_0028A7E8(func_0028A31C(), M2C_FIELD(var_s0, s32 *, 0x2C), 0);
    M2C_FIELD(var_s0, s32 *, 0x2C) = -1;
    func_0036EDE8(M2C_FIELD(var_s0, s32 *, 0x28));
    M2C_FIELD(var_s0, s32 *, 0x28) = 0;
    M2C_FIELD(var_s0, u8 *, 0x24) = 0U;
block_3:
    return;
}
