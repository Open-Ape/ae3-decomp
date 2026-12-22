#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E45A0();                  /* extern */
M2C_UNK func_001E744C();                  /* extern */
M2C_UNK func_001E7484();                  /* extern */
s128 *func_003704E8();                           /* extern */
s32 func_0037052C();                        /* extern */

void func_002B5AFC(void *arg0, s32 arg1) {
    u8 a1 = arg1;

    if (a1 != 0) {
        M2C_FIELD(arg0, u8 *, 0x48) = 0;
#ifndef VERSION_SCPS_15096
        M2C_FIELD(arg0, u8 *, 0x49) = 0;
#endif
        M2C_FIELD(arg0, u8 *, 0x4C) = 1;
    } else {
        M2C_FIELD(arg0, u8 *, 0x4C) = 0;
        M2C_FIELD(arg0, u8 *, 0x48) = 1;
#ifndef VERSION_SCPS_15096
        M2C_FIELD(arg0, u8 *, 0x49) = 1;
#endif
    }
    if ((u8)func_0037052C(M2C_FIELD(arg0, s32 *, 0x40), a1)) {
        func_001E744C(func_003704E8(M2C_FIELD(arg0, s32 *, 0x40)), M2C_FIELD(arg0, u8 *, 0x48));
#ifndef VERSION_SCPS_15096
        func_001E7484(func_003704E8(M2C_FIELD(arg0, s32 *, 0x40)), M2C_FIELD(arg0, u8 *, 0x49));
#endif
        func_001E45A0(func_003704E8(M2C_FIELD(arg0, s32 *, 0x40)), M2C_FIELD(arg0, u8 *, 0x4C));
    }
}
