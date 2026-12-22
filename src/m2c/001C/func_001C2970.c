#include "common.h"
#include "m2c_macros.h"

s32 func_001C2A68();                 /* extern */
s32 func_002BB0D0();                                /* extern */
M2C_UNK func_0036D610();            /* extern */

void func_001C2970(M2C_UNK **arg0) {
    s32 i;
    s32 count = func_002BB0D0();
    for (i = 0; i < count; i++) {
        s32 entry = func_001C2A68(*arg0, i);
        func_0036D610((u8 *)arg0 + 0x10, entry, entry);
    }
}
