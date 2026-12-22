#include "common.h"

s32 strcmp(s32, s32);                               /* extern */

s32 func_003A7318(s32 *arg0, u32 arg1, s32 arg2) {
    u32 i;

    for (i = 0; i < arg1; i++) {
        if (strcmp(arg0[i], arg2) == 0) {
            return i;
        }
    }
    return -1;
}
