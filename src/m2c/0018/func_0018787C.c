#include "common.h"

typedef struct { s32 *a; s32 n; s32 cnt; } T;
extern u8 D_00698E48[];
s32 func_0036F508(void *, s32, s32);

s32 func_0018787C(T *p) {
    s32 id = func_0036F508(D_00698E48, 0, p->cnt);
    s32 n = p->n;
    s32 k = 0;
    s32 i;
    for (i = 0; i < n; i++) {
        u32 off = i * 4;
        s32 *base = p->a;
        s32 *e = (s32 *)(off + (u32)base);
        s32 v = *e;
        if (v >= 0) {
            if (k == id) {
                *e = -1;
                p->cnt--;
                return v;
            }
            k++;
        }
    }
    return -1;
}
