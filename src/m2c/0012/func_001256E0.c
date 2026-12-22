#include "common.h"
#include "m2c_macros.h"

s32 func_0038AA78();              /* extern */
extern M2C_UNK (**D_0062E984)();
extern M2C_UNK D_00699D38;

s32 func_001256E0(void) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;

    temp_s0_2 = func_0038AA78(&D_00699D38, 0) == 5;
    temp_s0_3 = temp_s0_2 | (func_0038AA78(&D_00699D38, 0) == 6);
    temp_s0 = temp_s0_3 | (func_0038AA78(&D_00699D38, 0) == 7);
    return temp_s0 | (func_0038AA78(&D_00699D38, 0) == 8);
}
