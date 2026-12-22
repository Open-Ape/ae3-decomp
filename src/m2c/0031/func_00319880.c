#include "common.h"
#include "m2c_macros.h"

s32 func_0028A31C();                             /* extern */
s32 func_0028A3D0();         /* extern */
M2C_UNK func_0028A444();                    /* extern */
M2C_UNK func_0031A4A0();                          /* extern */
s32 func_0031A9D8();                        /* extern */
void func_0031A9EC(s32, s32, s32);
s32 func_0036EDAC();       /* extern */
M2C_UNK func_0042BDA0(); /* extern */
extern M2C_UNK D_00709068;
extern M2C_UNK D_00709090;
extern M2C_UNK D_007090A8;

s32 func_00319880(void *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x20];
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s32 *, 0) == 0) {
        func_0031A4A0();
        temp_v0 = func_0031A9D8(arg1, arg2);
        M2C_FIELD(arg0, s8 *, 0x14) = 0;
        M2C_FIELD(arg0, s32 *, 8) = -1;
        M2C_FIELD(arg0, s8 *, 0x15) = 0;
        temp_v0_2 = func_0036EDAC(temp_v0, &D_00709090, &D_00709068);
        M2C_FIELD(arg0, s32 *, 0) = temp_v0_2;
        func_0031A9EC(temp_v0_2, arg1, arg2);
        M2C_FIELD(arg0, s32 *, 0xC) = arg1;
        M2C_FIELD(arg0, s32 *, 0x10) = arg2;
        func_0042BDA0(sp, 0x20, &D_007090A8, M2C_FIELD(arg0, s32 *, 0));
        temp_v0_3 = func_0028A31C();
        temp_v0_4 = func_0028A3D0(temp_v0_3, sp, M2C_FIELD(arg0, s32 *, 0), 0);
        M2C_FIELD(arg0, s32 *, 4) = temp_v0_4;
        func_0028A444(temp_v0_3, temp_v0_4);
        var_v0 = 1;
    }
    return var_v0;
}
