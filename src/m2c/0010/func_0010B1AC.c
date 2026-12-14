#include "common.h"

s32 func_00236928(void);
s32 func_00236878(void);
s32 func_00236908(void);

s32 func_0010B1AC(void) {
    s32 r;
    if (func_00236928() != 0) {
        r = 1;
    } else if (func_00236878() != 0) {
        r = 1;
    } else {
        r = func_00236908() != 0;
    }
    return r;
}
