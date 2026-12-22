#include "common.h"
#include "m2c_macros.h"

f32 func_00105A18();                        /* extern */
M2C_UNK **(***func_0015DCDC(s32, s32))(M2C_UNK);    /* extern */
s32 func_001C55D8();                  /* extern */
s32 func_001C561C();                                /* extern */
s32 func_00246F88();                  /* extern */
M2C_UNK func_0035AB88(); /* extern */
extern M2C_UNK D_006B9BB8;
extern M2C_UNK D_006B9BD0;

f32 func_0010B138(s32 arg0, s32 arg1) {
    u8 sp[0x20];
    f32 var_f0;
    s32 temp_s0;
    s32 temp_v0;

    temp_s0 = func_00246F88(&D_006B9BB8, func_001C561C());
    func_0035AB88(sp, &D_006B9BD0);
    temp_v0 = func_001C55D8(temp_s0, sp);
    var_f0 = 0.0f;
    if (temp_v0 != 0) {
        var_f0 = func_00105A18(temp_v0 + 0x24, arg1);
    }
    return var_f0;
}
