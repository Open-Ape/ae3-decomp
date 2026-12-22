#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003167E0();                /* extern */
s32 func_00316808();                             /* extern */
s32 func_00316814();                             /* extern */
M2C_UNK func_00316820();                         /* extern */
s32 func_00317BD4();                          /* extern */

void func_00562AC4(void *arg0) {
    M2C_UNK var_a1;
    s32 temp_s1;
    u8 var_t6;
    void *temp_s0;
    void *temp_t7;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    temp_s1 = M2C_FIELD(temp_s0, s32 *, 0x20);
    if (func_00316814(temp_s1) != 0) {
        var_t6 = 1;
        if (func_00317BD4(temp_s0) != 0) {
            temp_t7 = M2C_FIELD(temp_s0, void **, 0x18);
            M2C_FIELD(temp_t7, s8 *, 0x80) = 1;
            var_t6 = M2C_FIELD(temp_t7, u8 *, 0x81);
        }
        if (var_t6 != 0) {
            if ((((s32) M2C_FIELD(temp_s0, s32 *, 0xC) >> 6) & 1) && (*M2C_FIELD(arg0, s32 **, 0x18) != 0)) {
                var_a1 = 1;
                func_003167E0(temp_s1, var_a1);
                return;
            }
            func_00316820(temp_s1);
            var_a1 = 0;
            if (func_00316808(temp_s1) < 3) {

            } else {
                func_003167E0(temp_s1, var_a1);
            }
        }
    }
}
