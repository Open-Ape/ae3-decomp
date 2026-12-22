#include "common.h"

s32 func_00105C24(f32 *arg0, s32 arg1, f32 fparg0) {
    s32 i;

    if (arg0[0] < fparg0) {
        return 0;
    }
    for (i = 1; i < arg1; i++) {
        if (arg0[i] <= fparg0) {
            break;
        }
    }
    return i - 1;
}
