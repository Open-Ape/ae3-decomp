#include "common.h"
#include "m2c_macros.h"

s32 func_001D2120();                 /* extern */
s32 func_002BB0D0();                                /* extern */
M2C_UNK func_0036D610();            /* extern */

void func_001D2028(M2C_UNK **arg0) {
    s32 count = func_002BB0D0();
    s32 i;
    for (i = 0; i < count; ++i) {
        s32 value = func_001D2120(*arg0, i);
        func_0036D610((u8 *)arg0 + 0x10, value, value);
    }
}
