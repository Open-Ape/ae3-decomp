#include "common.h"

extern s8 D_0072D520;
extern s32 D_0072D528;
s32 func_00207F84(void *);
s32 func_0057B9A0(s32 *, void *);

s32 func_00316F6C(void *p) {
    if (func_00207F84(p)) {
        return 1;
    }
    if (!D_0072D520) {
        D_0072D520 = 1;
        D_0072D528 = 0;
    }
    return func_0057B9A0(&D_0072D528, p);
}
