#include "common.h"

s32 func_00290E3C();                                /* extern */

s32 func_002358C4(s32 arg0, s32 arg1) {
    s32 *p;
    s32 i;

    p = (s32 *)((u8 *)func_00290E3C(arg0) + 0x38);
    for (i = 2; i >= 0; i--) {
        if (*p < arg1) {
            return i + 1;
        }
        p--;
    }
    return 0;
}
