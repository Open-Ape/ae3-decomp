/* matching device: -Os -G0 -fno-delayed-branch for instruction scheduling and register allocation. */
#include "common.h"

typedef struct { void **p; s32 b; } Lookup;
extern void *D_006490C0;
s32 func_002445E4(void *, u128, s32, s32, s32, Lookup *);
void func_0044BE94(Lookup *);

void *func_00238BF8(u128 key)
{
    Lookup l;
    void *r;
    l.p = NULL;
    l.b = 0;
    s32 ok = func_002445E4(D_006490C0, key, 0xFF, 0, 0, &l);
    Lookup *addr = &l;
    r = ok ? *l.p : NULL;
    /* matching device: Keep the cleanup address live through the result selection. */
    __asm__("" : "+r"(addr) : "r"(r));
    func_0044BE94(addr);
    return r;
}
