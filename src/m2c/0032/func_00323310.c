#include "common.h"
#include "m2c_macros.h"

s32 (***func_0020B754(s64))(M2C_UNK);               /* extern */
M2C_UNK func_003245A0(); /* extern */
M2C_UNK **func_0041B800();                   /* extern */
void func_00580418(void *, s32);             /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* static */
extern M2C_UNK D_006B1B00;

M2C_UNK **func_00323310(s32 arg0) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;
    s32 var_s2;

    var_s2 = arg0;
    var_s0 = func_0041B800(0x40);
    temp_v0 = func_0041B800(0x40);
    var_s1 = temp_v0;
    func_00580418(temp_v0, var_s2);
    func_003245A0(var_s0, var_s2, var_s1);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B1B00;
    M2C_FIELD(var_s0, s32 *, 0x38) = (s32) M2C_FIELD(var_s0, s32 *, 0x2C);
    return var_s0;
}
