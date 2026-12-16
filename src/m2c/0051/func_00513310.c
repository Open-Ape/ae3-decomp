#include "common.h"
#include "m2c_macros.h"

s32 func_0027F090();
void *** func_00281870();
s32 func_00281994();
void func_00513A9C();
void func_00513B74();

void func_00513310(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    void *var_s0;
    void *temp_v0;
    void *var_s1;

    var_s1 = arg0;
    func_00513A9C(var_s1, sp);
    var_s0 = var_s1 + 0x20;
    M2C_FIELD(sp, s8 *, 0x10) = 0;
    func_00513B74(var_s1 + 4, (sp + 0x10));
    M2C_FIELD(var_s1, _Bool *, 0x14) = 0;
    temp_v0 = (void *)func_00281994(func_00281870());
    M2C_FIELD(var_s1, void **, 0x40) = temp_v0;
    if (M2C_FIELD(temp_v0, s32 *, 0x4C) != 0) {
        func_0027F090(temp_v0, var_s0);
        M2C_FIELD(var_s1, _Bool *, 0x14) = 1;
    }
}
