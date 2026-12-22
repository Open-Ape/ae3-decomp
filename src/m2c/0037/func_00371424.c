#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036D610();             /* extern */
s32 *func_0036D6F4();                            /* extern */

void func_00371424(s32 *arg0, s32 arg1, s32 arg2) {
    s32 *temp_v0;
    s32 *temp_v0_2;
    s32 temp_s0;

    temp_s0 = *arg0;
    temp_v0 = func_0036D6F4(temp_s0, arg1);
    if (temp_v0 != NULL) {
        *temp_v0 = arg2;
        return;
    }
    temp_v0_2 = func_0036F1EC(temp_s0 + 8);
    *temp_v0_2 = arg2;
    func_0036D610(temp_s0, arg1, temp_v0_2);
}
