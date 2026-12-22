#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00248674(s32, s32);                    /* extern */
M2C_UNK func_00506354(void *, u128, u128, u128, s32, f32);                         /* extern */
extern s32 D_00649394;

void func_00247CAC(s32 *arg0, u128 arg1, u128 arg2, u128 arg3, s32 arg4, f32 argf0) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        func_00506354(temp_s0, arg1, arg2, arg3, arg4, argf0);
    }
    func_00248674(*arg0, temp_s0);
}
