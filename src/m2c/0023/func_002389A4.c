#include "common.h"

typedef struct { void *vt; s32 x; } L;
typedef struct { u8 pad[4]; void *f4; u8 b8; } S;
extern char D_006AE8B0[], D_006A31D0[];
void func_0027242C(void *, L *);

void func_002389A4(S *p, s32 x) {
    if (p->f4 != NULL) {
        L l;
        l.vt = D_006AE8B0;
        l.x = x;
        func_0027242C(p->f4, &l);
        l.vt = D_006A31D0;
        /* matching device: restore the callback vtable before setting the flag. */
        __asm__ volatile ("" : : "m"(l.vt) : "memory");
        p->b8 = 1;
    }
}
