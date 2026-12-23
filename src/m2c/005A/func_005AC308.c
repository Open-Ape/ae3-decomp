#include "common.h"
#include "m2c_macros.h"

s32 func_00325E2C();
void *func_00326030(s32);
s32 func_00351218();
s32 func_005AC7DC();
extern M2C_UNK D_00710D50;

struct S8 { s32 a; s32 b; };
s32 func_005AC308(M2C_UNK *arg0) {
    M2C_UNK *var_s1;
    s32 temp_t7;
    void *var_s0;

    var_s1 = arg0;
    var_s0 = M2C_FIELD(arg0, void **, 0x20);
    if (func_00325E2C(var_s0) == 0) {
        goto block_3;
    }
    return (s32)func_00326030((s32)var_s0);
block_3:
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0x468) - 1;
    M2C_FIELD(var_s0, s32 *, 0x468) = temp_t7;
    if (temp_t7 != 0) {
        goto block_6;
    }
    {
        s32 *src = (s32 *)&D_00710D50;
        s32 a = src[0];
        s32 b = src[1];
        M2C_FIELD(var_s1, s32 *, 0x2C) = a;
        M2C_FIELD(var_s1, s32 *, 0x30) = b;
    }
    return func_00351218(var_s1);
block_6:
    return func_005AC7DC(var_s1);
}
