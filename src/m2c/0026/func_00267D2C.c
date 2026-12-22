#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023B8C4();           /* extern */
M2C_UNK func_0023BA7C();              /* extern */
M2C_UNK func_002535D8();            /* extern */
M2C_UNK *func_0041B800();                    /* extern */

u8 func_00267D2C(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK *temp_v0;

    if (arg3 == 0) {
        func_002535D8(M2C_FIELD(arg0, s32 *, 0x3C) + (arg1 << 7), arg2, arg0);
        M2C_FIELD(arg0, s32 *, 0x28) = 0;
        if (M2C_FIELD(arg0, M2C_UNK **, 0xFC) == NULL) {
            temp_v0 = func_0041B800(0x150);
            func_0023B8C4(temp_v0, arg0);
            M2C_FIELD(arg0, M2C_UNK **, 0xFC) = temp_v0;
        }
        if (arg1 > 0) {
            func_0023BA7C(M2C_FIELD(arg0, M2C_UNK **, 0xFC), arg1);
        }
    }
    return 1;
}
