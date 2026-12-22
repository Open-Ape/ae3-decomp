#include "common.h"

s32 func_002369B4();                                /* extern */
extern u8 D_00647930;

s32 func_00371DE4(s32 arg0) {
    if (D_00647930 != 0 && func_002369B4() == 0) {
        if ((u32)(arg0 - 0xA) < 2U) {
            return 0;
        }
    }
    return arg0;
}
