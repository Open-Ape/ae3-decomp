#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
M2C_UNK func_0038D2DC();
M2C_UNK func_0038D610();
void func_0038DA5C();

void func_0038BF68(void *arg0, s32 arg1, s32 arg2) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_s0;
    s32 var_s2;
    s32 var_s3;
    void *var_s1;

    var_s1 = arg0;
    var_s3 = arg2;
    var_s2 = arg1;
    if (M2C_FIELD(var_s1, u8 *, 4) == 0) {
        temp_v0 = _Znwj(0x1C);
        M2C_FIELD(temp_v0, M2C_UNK **, 0) = NULL;
        var_s0 = temp_v0;
        M2C_FIELD(temp_v0, s32 *, 8) = 0;
        M2C_FIELD(temp_v0, s32 *, 4) = 0;
        M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
        M2C_FIELD(var_s1, M2C_UNK ***, 0) = temp_v0;
        func_0038D2DC(temp_v0, var_s2);
        func_0038D610(var_s0, var_s3);
        func_0038DA5C(M2C_FIELD(var_s1, M2C_UNK ***, 0), 0xC);
        M2C_FIELD(var_s1, _Bool *, 5) = 0;
        M2C_FIELD(var_s1, s32 *, 0x10) = 0;
        M2C_FIELD(var_s1, _Bool *, 4) = 1U;
        M2C_FIELD(var_s1, f32 *, 0xC) = (f32) (M2C_FIELD(*M2C_FIELD(var_s1, M2C_UNK ***, 0), f32 *, 8) - 1.0f);
    }
}
