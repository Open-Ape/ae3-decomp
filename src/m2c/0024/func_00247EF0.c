#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00248674(s32, s32);                    /* extern */
M2C_UNK func_00506A6C(void *, void *, u128);                         /* extern */
extern s32 D_00649394;

void func_00247EF0(s32 *arg0, void *arg1, u128 arg2) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        func_00506A6C(temp_s0, arg1, arg2);
    }
    func_00248674(*arg0, temp_s0);
}
