#include "common.h"

s32 DIntr(void);
s32 func_0043FBF0(void);
s32 D_0072C650[2];

void func_003FF9B8(void) {
    s32 intr = DIntr();
    D_0072C650[0] |= 0xFFFFFF;
    D_0072C650[1] |= 0xFFFFFF;
    if (intr)
        func_0043FBF0();
}
