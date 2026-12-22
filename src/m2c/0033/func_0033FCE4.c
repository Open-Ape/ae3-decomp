#include "common.h"
#include "m2c_macros.h"

s32 func_00236928();                                /* extern */
M2C_UNK func_0026FB24();              /* extern */
s32 func_0029157C();                                /* extern */
M2C_UNK func_002915EC();                    /* extern */
M2C_UNK func_0033FD90();                      /* extern */
M2C_UNK func_00349B2C();              /* extern */
extern u8 D_00647930;
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
#endif
extern M2C_UNK D_00649910;
extern s32 D_006499D4;
extern M2C_UNK D_00711110;

void func_0033FCE4(void *arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s1;
    void *var_s2;

    var_s0 = -1;
    var_s2 = arg0;
    var_s1 = D_006499D4 + arg1;
#ifdef VERSION_SCPS_15096
    var_s0 = (D_006354CC == 1) ? 0x64 : -1;
#else
    var_s0 = (D_00647930 != 0) ? 0x64 : -1;
#endif
    var_s0 = (func_00236928() != 0) ? 0x3E8 : var_s0;
    if ((var_s0 > 0) && (var_s1 >= var_s0)) {
        var_s1 -= var_s0;
        func_0033FD90(var_s2);
        func_00349B2C(M2C_FIELD(var_s2, s32 *, 0x40) + 0x3D0, &D_00711110);
    }
    func_0026FB24(&D_00649910, var_s1);
    func_002915EC(func_0029157C(), var_s1);
}
