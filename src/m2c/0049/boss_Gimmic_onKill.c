#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8();
M2C_UNK func_00103F8C();
s32 (***func_0015DCDC(s32, s32))(M2C_UNK);

void boss_Gimmic_onKill(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    func_00103DD8(arg0);
    func_00103F8C(var_s0, M2C_FIELD(var_s0, s32 *, 0x12C));
    func_00103F8C(var_s0, M2C_FIELD(var_s0, s32 *, 0x128));
    M2C_FIELD(var_s0, s32 *, 0x128) = 0;
    M2C_FIELD(var_s0, s32 *, 0x12C) = 0;
    return;
}
