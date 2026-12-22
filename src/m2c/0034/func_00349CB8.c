#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003622A8(s32, M2C_UNK);                /* extern */
s32 func_0037052C(s32, s32);                        /* extern */
extern s32 D_00697640;

void func_00349CB8(s32 arg0, s32 arg1) {
    s32 *temp_s0;

    temp_s0 = &(&D_00697640)[arg1];
    if (func_0037052C(*temp_s0, arg1 * 4) & 0xFF) {
        func_003622A8(*temp_s0, 0);
        *temp_s0 = 0;
    }
}
