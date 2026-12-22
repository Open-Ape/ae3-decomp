#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_001EF4CC();       /* extern */
void func_001EF708(M2C_UNK *, M2C_UNK *);       /* extern */
M2C_UNK *func_001EF82C();       /* extern */
void func_00369768(void *, M2C_UNK *);       /* extern */
M2C_UNK func_0036988C();              /* extern */
M2C_UNK *func_003704E8();      /* extern */
M2C_UNK *func_0041B800();                    /* extern */
extern M2C_UNK *D_00697F10;
extern M2C_UNK D_007140B8;

M2C_UNK *func_00360108(s32 arg0, s32 arg1, M2C_UNK *arg2, M2C_UNK *arg3) {
    M2C_UNK *temp_v0;
    M2C_UNK *temp_v0_2;
    M2C_UNK *var_s0;
    M2C_UNK *var_s1;
    M2C_UNK *var_s3;
    s32 var_s2;

    var_s0 = arg3;
    var_s2 = arg1;
    var_s3 = arg2;
    temp_v0 = func_0041B800(0x18);
    var_s1 = temp_v0;
    func_00369768(temp_v0, var_s0);
    temp_v0_2 = func_001EF4CC(func_003704E8(func_001EF82C(func_003704E8(M2C_FIELD(D_00697F10, M2C_UNK **, 0xC)), &D_007140B8)), var_s1);
    var_s0 = temp_v0_2;
    func_0036988C(func_003704E8(temp_v0_2), var_s2);
    func_001EF708(func_003704E8(var_s0), var_s3);
    return var_s0;
}
