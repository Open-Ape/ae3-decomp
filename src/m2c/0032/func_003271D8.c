#include "common.h"
#include "m2c_macros.h"

void *func_0041B800();                       /* extern */
void func_00583460(void *, void *);              /* extern */
extern M2C_UNK D_006B1D20;

void *func_003271D8(void *arg0) {
    void *temp_v0;
    void *var_s0;
    void *var_s1;
    void *var_s2;

    var_s2 = arg0;
    var_s0 = func_0041B800(0x40);
    temp_v0 = func_0041B800(0xE0);
    var_s1 = temp_v0;
    func_00583460(temp_v0, var_s2);
    func_003245A0(var_s0, var_s2, var_s1);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B1D20;
    M2C_FIELD(var_s0, s32 *, 0x38) = (s32) M2C_FIELD(var_s0, s32 *, 0x2C);
    return var_s0;
}
