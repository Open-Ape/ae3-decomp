#include "common.h"
#include "m2c_macros.h"

s32 func_001C81F0();                 /* extern */
s32 func_002BB0D0();                                /* extern */
M2C_UNK func_0036D610();            /* extern */

void func_001C80F8(u8 *arg0) {
    s32 i;
    s32 n;
    s32 v;

    n = func_002BB0D0();
    for (i = 0; i < n; i++) {
        v = func_001C81F0(*(s32 *)arg0, i);
        func_0036D610(arg0 + 0x10, v, v);
    }
}
