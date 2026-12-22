#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
s32 DIntr();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
s32 func_00102FB0(void *arg0);                      /* static */

s32 func_00101930(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;

    temp_s1 = DIntr();
    temp_s0 = func_00102FB0(arg0);
    if (temp_s1 != 0) {
        func_0043FBF0();
    }
    return temp_s0;
}
