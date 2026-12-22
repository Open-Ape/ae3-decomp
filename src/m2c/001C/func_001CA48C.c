#include "common.h"
#include "m2c_macros.h"

s32 func_001CA584();                 /* extern */
s32 func_002BB0D0();                                /* extern */
M2C_UNK func_0036D610();            /* extern */

void func_001CA48C(M2C_UNK **arg0) {
    s32 n;
    s32 i;
    s32 v;

    n = func_002BB0D0();
    for (i = 0; i < n; i++) {
        v = func_001CA584(*arg0, i);
        func_0036D610((u8 *)arg0 + 0x10, v, v);
    }
}
