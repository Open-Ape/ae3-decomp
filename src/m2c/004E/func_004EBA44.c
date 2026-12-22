#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AE518;

void func_004EBA44(void *arg0) {
    s128 temp_t7;
    void *var_s0;

    var_s0 = arg0;
    func_004EB7AC(arg0);
    M2C_FIELD(var_s0, s32 *, 0x224) = 0;
    M2C_FIELD(var_s0, s32 *, 0x220) = -1;
    M2C_FIELD(var_s0, s32 *, 0x1D0) = 0;
    M2C_FIELD(var_s0, s8 *, 0x1D4) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1DC) = 0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006AE518;
    M2C_FIELD(var_s0, s32 *, 0x1E0) = 0;
    temp_t7 = 0;
    M2C_FIELD(var_s0, s32 *, 0x1E4) = 0;
    M2C_FIELD(var_s0, s128 *, 0x210) = temp_t7;
    M2C_FIELD(var_s0, s128 *, 0x200) = temp_t7;
}
