#include "common.h"
#include "m2c_macros.h"

s32 func_001BB4E4();                        /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
s32 func_002BB0D0();                                /* extern */
M2C_UNK func_0036D610();            /* extern */

void func_001BB3EC(s32 *arg0) {
    s32 i;
    s32 n;

    n = func_002BB0D0();
    for (i = 0; i < n; i++) {
        s32 v = func_001BB4E4(*arg0, i);
        func_0036D610((u8 *)arg0 + 0x10, v, v);
    }
}
