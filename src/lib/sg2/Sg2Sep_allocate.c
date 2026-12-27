#include "common.h"

s32 DIntr(void);
s32 EIntr(void);
s32 sh_alloc(s32 size, void *pool);
s32 *sh_getPointer(s32 h);
s32 sg2_clearMemory(void *p, s32 size);
extern u8 D_0072C4C0[];
s32 D_0072C634;

s32 Sg2Sep_allocate(void) {
    s32 old = DIntr();
    s32 h = sh_alloc(0x48, D_0072C4C0);
    s32 *p = sh_getPointer(h);
    s32 n;
    sg2_clearMemory(p, 0x48);
    n = D_0072C634;
    p[2] = n;
    n++;
    p[0] = 0;
    p[5] = -1;
    p[6] = -1;
    p[3] = -1;
    D_0072C634 = n;
    if (old) {
        EIntr();
    }
    return h;
}

