#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023DEC0();                 /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A4DC();                        /* extern */
s32 func_0028A53C();                        /* extern */

void func_0017CFE8(void *arg0, void *arg1) {
    s32 temp_v0;
    s32 var_s0;
    void *var_s1;
    void *var_s2;

    var_s1 = arg0;
    M2C_FIELD(var_s1, void **, 0x28) = arg1;
    var_s2 = arg1;
    func_0023DEC0(M2C_FIELD(var_s2, s32 *, 4), arg0 + 4);
    M2C_FIELD(var_s1, f32 *, 0x4C) = (f32) M2C_FIELD(var_s1, f32 *, 0x18);
    temp_v0 = func_0028A31C();
    var_s0 = temp_v0;
    M2C_FIELD(var_s1, s32 *, 0x44) = func_0028A4DC(var_s0, func_0028A53C(temp_v0, M2C_FIELD(var_s2, s32 *, 0)));
    M2C_FIELD(var_s1, s32 *, 0x48) = func_0028A4DC(var_s0, func_0028A53C(var_s0, M2C_FIELD(var_s2, void **, 8)));
}
