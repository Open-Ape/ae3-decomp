#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E1E6C();                      /* extern */
M2C_UNK func_001E8380();                   /* extern */
M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_00252B8C();                 /* extern */
s32 func_00252E1C();                                /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                        /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
M2C_UNK func_0042CF98();  /* extern */
M2C_UNK func_0042D300();  /* extern */
extern M2C_UNK D_006AF928;
extern M2C_UNK D_006EE620;
extern M2C_UNK D_006EE628;

void func_00289A5C(u8 *arg0) {
    u8 sp[0x80];
    u8 *var_s0;
    u8 *temp_s0;
    s32 temp_s1;
    s32 var_s1;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AF928;
    if (M2C_FIELD(arg0, s8 *, 0x50) != 0) {
        var_s0 = arg0;
        var_s1 = 0x15;
        do {
            if (func_0037052C(M2C_FIELD(var_s0, s32 *, 0xF0)) & 0xFF) {
                func_001F0268(func_003704E8(M2C_FIELD(var_s0, s32 *, 0xF0)));
            }
            var_s1 -= 1;
            var_s0 += 4;
        } while (var_s1 >= 0);
        temp_s0 = arg0 + 0x50;
        temp_s1 = func_00252E1C();
        func_001E8380(temp_s0);
        func_0042D300(sp, arg0 + 0x10, 0x80);
        func_0042CF98(sp, &D_006EE620, 0x80);
        func_0042CF98(sp, temp_s0, 0x80);
        func_0042CF98(sp, &D_006EE628, 0x80);
        func_00252B8C(temp_s1, sp);
    }
    func_001E1E6C(arg0 + 0xC);
    func_0041A3B0(arg0);
}
