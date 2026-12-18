#include "common.h"

extern u8 D_00771798[];
extern s8 D_0072C7A0;
extern void func_0049A688(void *);
extern _Bool func_001DA880(void *, s32, u8, s32);
extern u8 func_001DB6A4(void *, s32, s32 *);
extern _Bool func_001DB798(void *, s32);

s32 func_0024F5F8(s32 *file, u8 mode)
{
    u8 *dev;

    if (file[1] < 0)
        return 1;
    if (!D_0072C7A0) {
        func_0049A688(D_00771798);
        D_0072C7A0 = 1;
    }
    dev = D_00771798;
    if (func_001DA880(dev, file[1], mode, 0)) {
        func_001DB6A4(dev, file[1], file + 2);
        func_001DB798(dev, file[1]);
        file[1] = -1;
        return 1;
    }
    return 0;
}
