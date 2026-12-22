#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00248674(s32, s32);                    /* extern */
M2C_UNK func_005066C0(void *, u128, u128, s32, f32);                         /* extern */
extern s32 D_00649394;

void func_00247D3C(s32 *arg0, s128 a, s128 b, s32 arg3, f32 size) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        func_005066C0(temp_s0, a, b, arg3, size);
    }
    func_00248674(*arg0, temp_s0);
}
