#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004432CC();                      /* extern */
extern M2C_UNK D_006AA858;

void func_004B58AC(void *arg0) {
    void *var_s0;

    M2C_FIELD(arg0, s32 *, 4) = 0;
    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AA858;
    M2C_FIELD(var_s0, s32 *, 8) = 0;
    M2C_FIELD(var_s0, s32 *, 0xC) = 0;
    func_004432CC(arg0 + 0x10);
    M2C_FIELD(var_s0, s16 *, 0x2F0) = -1;
    M2C_FIELD(var_s0, s16 *, 0x2F2) = -1;
    return;
}
