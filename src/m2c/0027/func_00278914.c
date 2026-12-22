#include "common.h"
#include "m2c_macros.h"

void func_00278914(u8 *arg0, s32 arg1, u8 arg2) {
    s32 i;

    if (M2C_FIELD(arg0, s32 *, 0x74) < arg1) {
        M2C_FIELD(arg0, s32 *, 0x74) = arg1;
    }
    if (arg2) {
        if (arg1 == 2) {
            for (i = 0; i < M2C_FIELD(arg0, s32 *, 0x7C); i++) {
                func_00278914(((u8 **)(arg0 + 0x80))[i], 1, 0);
            }
        }
    }
}
