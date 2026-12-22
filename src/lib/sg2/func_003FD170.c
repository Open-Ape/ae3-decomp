#include "common.h"

s32 DIntr(void);
s32 func_0043FBF0(void);
s32 D_0072C4B8;

void func_003FD170(void) {
    s32 old = DIntr();
    D_0072C4B8 = 0;
    if (old) {
        func_0043FBF0();
    }
}
