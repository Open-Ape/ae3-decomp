#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00279B84();                   /* extern */
M2C_UNK func_00279D14();         /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
void **func_0041B800();                      /* extern */
M2C_UNK func_0051A288();                   /* extern */
extern M2C_UNK *D_00649DB0;

void func_0027A14C(s32 arg0, s32 arg1) {
    M2C_UNK **var_s3;
    M2C_UNK *temp_v0;
    M2C_UNK *var_s0;
    s32 var_s1;
    s32 var_s2;

    var_s3 = &D_00649DB0;
    var_s1 = arg0;
    var_s2 = arg1 & 0xFF;
    var_s0 = D_00649DB0;
    if (var_s0 != NULL) {
        func_00279B84(var_s0);
        func_0041A3B0(var_s0);
    }
    temp_v0 = func_0041B800(0x90);
    var_s0 = temp_v0;
    func_0051A288(temp_v0);
    D_00649DB0 = var_s0;
    func_00279D14(var_s0, var_s1, var_s2);
}
