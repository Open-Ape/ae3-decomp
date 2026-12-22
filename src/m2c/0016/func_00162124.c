#include "common.h"

s32 func_00160734();                                /* extern */
s32 func_00161DD8(s32);                             /* extern */

s32 func_00162124(s32 arg0) {
    if (!(func_00160734() & 0x8000)) {
        return func_00161DD8(arg0 + 0x50);
    }
    return 0x8000;
}
