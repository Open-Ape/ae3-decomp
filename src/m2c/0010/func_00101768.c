#include "common.h"
#include "m2c_macros.h"

s32 func_00102B94(s32, s32);                        /* extern */
M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
s32 DIntr();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */

s32 func_00101768(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s2;

    temp_s2 = DIntr();
    temp_s0 = func_00102B94(arg0, arg1);
    if (temp_s2 != 0) {
        func_0043FBF0();
    }
    return temp_s0;
}
