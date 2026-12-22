#include "common.h"

s32 DIntr(void);
s32 func_0043FBF0(void);
s32 sh_alloc(s32 size, void *pool);
s32 *func_00403410(s32 h);
s32 func_00403BF0(void *p, s32 size);
extern u8 D_0072C4C0[];
s32 D_0072C634;

s32 func_003FC1D0(void) {
    s32 old = DIntr();
    s32 h = sh_alloc(0x48, D_0072C4C0);
    s32 *p = func_00403410(h);
    s32 n;
    func_00403BF0(p, 0x48);
    n = D_0072C634;
    p[2] = n;
    n++;
    p[0] = 0;
    p[5] = -1;
    p[6] = -1;
    p[3] = -1;
    D_0072C634 = n;
    if (old) {
        func_0043FBF0();
    }
    return h;
}

