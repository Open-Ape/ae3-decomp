#include "common.h"
#include "m2c_macros.h"

void *func_001C2230();                      /* extern */
s32 func_001C2298();                                /* extern */
s32 func_00246F88();                  /* extern */
extern M2C_UNK D_006BEB58;

void func_0046D35C(M2C_UNK *arg0) {
    M2C_UNK *var_s0;
    void *temp_v0;

    var_s0 = arg0;
    temp_v0 = func_001C2230(func_00246F88(&D_006BEB58, func_001C2298()), 0);
    M2C_FIELD(var_s0, f32 *, 0x128) = M2C_FIELD(temp_v0, f32 *, 0x34);
    M2C_FIELD(var_s0, s32 *, 0x12C) = M2C_FIELD(temp_v0, s32 *, 0x5C);
}
