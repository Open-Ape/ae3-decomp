#include "common.h"
#include "m2c_macros.h"

M2C_UNK exit(M2C_UNK);                              /* extern */
s32 func_0028A31C();                                /* extern */
M2C_UNK func_0028A7C4();                    /* extern */
s32 func_003A7498();                             /* extern */
extern s32 (*D_006AF100)(void *, s32);
extern s32 (*D_006AF178)(void *, s32);

s32 func_002535D8(void *arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg2, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
    if (arg1 != 0) {
        if (func_003A7498(arg1) != 0) {
            goto block_2;
        }
    } else {
block_2:
        exit(1);
    }
    func_0028A7C4(func_0028A31C(), M2C_FIELD(arg0, s32 *, 4));
    M2C_FIELD(arg0, s8 *, 0) = 1;
    return 1;
}
