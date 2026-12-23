#include "common.h"
#include "m2c_macros.h"

s32 func_00102B94(s32, s32);
M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);
s32 DIntr();
M2C_UNK EIntr();

s32 func_00101768(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s2;

    temp_s2 = DIntr();
    temp_s0 = func_00102B94(arg0, arg1);
    if (temp_s2 != 0) {
        EIntr();
    }
    return temp_s0;
}
