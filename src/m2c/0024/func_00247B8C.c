#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00248674(s32, s32);                    /* extern */
M2C_UNK func_0050611C(void *, u128, u128, u128, u128, u128, u128, s32);                         /* extern */
extern s32 D_00649394;

void func_00247B8C(s32 *arg0, u128 arg1, u128 arg2, u128 arg3, u128 arg4, u128 arg5, u128 arg6, s32 arg7) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        func_0050611C(temp_s0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    func_00248674(*arg0, temp_s0);
}
