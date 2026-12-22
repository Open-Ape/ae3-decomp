#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B8F0();                  /* extern */
void func_0031D540(void *, void *, s32, s32); /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK D_00697030;
extern s128 D_007095D0;

M2C_UNK **func_00321788(s32 arg0, s32 arg1) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_s0;
    s32 var_s1;
    s32 var_s2;

    var_s1 = arg0;
    var_s2 = arg1;
    temp_v0 = func_0041B800(0x510);
    var_s0 = temp_v0;
    func_0031D540(temp_v0, &D_00697030, var_s1, var_s2);
    M2C_FIELD(M2C_FIELD(*var_s0, void *(**)(M2C_UNK **, s128), 0x18)(var_s0, D_007095D0), s32 *, 4) = 2;
    func_0020B8F0(var_s0);
    return var_s0;
}
