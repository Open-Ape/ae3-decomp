#include "common.h"
#include "m2c_macros.h"

s32 func_0020BA94();                                /* extern */
M2C_UNK func_00542F40(s32);                         /* extern */
extern u8 D_00635548;

void func_00542EF4(s32 arg0) {
    s32 temp_v0;

    if (D_00635548 == 0) {
        temp_v0 = func_0020BA94();
        if (temp_v0 == arg0) {
            func_00542F40(temp_v0);
        }
    }
}
