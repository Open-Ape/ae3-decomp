#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00339484(s32, M2C_UNK);                /* extern */
s32 func_003509A0();                                /* extern */
s32 func_00350A0C(s32);                             /* extern */
extern s32 D_0069721C;

void func_003395B0(void) {
    s32 temp_v0;

    temp_v0 = func_003509A0();
    if (func_00350A0C(temp_v0) > 0) {
        if (temp_v0 == 2) {
            func_00339484(D_0069721C, 1);
        }
    }
}
