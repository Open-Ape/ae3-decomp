#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00159C04();                         /* extern */
s32 func_00159C20();                                /* extern */
M2C_UNK **func_00208C38();                          /* extern */
M2C_UNK func_00252AE4();                    /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK **func_0041B800();                   /* extern */
s32 func_00428C48();                             /* extern */
M2C_UNK func_004D9788();                  /* extern */
extern s32 D_00647924;

M2C_UNK **func_00208B74(void) {
    M2C_UNK **temp_v0;
    s32 temp_s0;

    if (D_00647924 != 0) {
        func_00159C04(func_00428C48(D_00647924));
        temp_s0 = func_00252E1C();
        func_00252AE4(temp_s0, func_00159C20());
        return func_00208C38();
    }
    temp_v0 = func_0041B800(0xE0);
    func_004D9788(temp_v0);
    return temp_v0;
}
