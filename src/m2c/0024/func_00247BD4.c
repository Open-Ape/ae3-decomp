#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00248674(s32, s32);                    /* extern */
M2C_UNK func_005061EC(void *, void *, u128, int);                         /* extern */
extern s32 D_00649394;

void func_00247BD4(s32 *arg0, void *arg1, u128 arg2, int arg3) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        func_005061EC(temp_s0, arg1, arg2, arg3);
    }
    func_00248674(*arg0, temp_s0);
}
