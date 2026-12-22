#include "common.h"
#include "m2c_macros.h"

void *(***func_0015DCDC(s32, s32))(M2C_UNK);        /* extern */
M2C_UNK **func_0041B800();                   /* extern */
void func_00475A84(void *, void *);

M2C_UNK **func_001134A4(M2C_UNK **arg0) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;

    var_s1 = arg0;
    temp_v0 = func_0041B800(0x60);
    var_s0 = temp_v0;
    func_00475A84(temp_v0, var_s1);
    return var_s0;
}
