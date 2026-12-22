#include "common.h"
#include "m2c_macros.h"

s32 func_0028A31C();                                /* extern */
s32 func_0028A3D0();       /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
s32 func_0042BDA0(void *, s32, void *, ...);
extern M2C_UNK D_007091E0;

void func_0031AA50(void *arg0, void *arg1) {
    u8 sp[0x20];
    void *var_s0;

    var_s0 = arg1;
    if (var_s0 == NULL) {
        func_0042BDA0(sp, 0x20, &D_007091E0, M2C_FIELD(arg0, s32 *, 0));
        var_s0 = sp;
    }
    M2C_FIELD(arg0, s32 *, 4) = func_0028A3D0(func_0028A31C(), var_s0, M2C_FIELD(arg0, s32 *, 0), 0);
}
