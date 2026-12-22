#include "common.h"
#include "m2c_macros.h"

s32 *func_0036F1EC();                          /* extern */

void func_003714F4(s32 *arg0, s128 *arg1, void *arg2) {
    s32 *temp_s2;
    s32 *temp_v0;
    s32 *temp_v0_2;
    s32 temp_s0;

    temp_s0 = *arg0;
    temp_s2 = temp_s0 + 4;
    temp_v0 = func_0036D6F4(temp_s2, arg1);
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s128 *, 0) = (s128) M2C_FIELD(arg2, s128 *, 0);
        M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
        return;
    }
    temp_v0_2 = func_0036F1EC(temp_s0 + 0x18);
    M2C_FIELD(temp_v0_2, s128 *, 0) = (s128) M2C_FIELD(arg2, s128 *, 0);
    M2C_FIELD(temp_v0_2, s128 *, 0x10) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
    func_0036D610(temp_s2, arg1, temp_v0_2);
}
