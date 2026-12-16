#include "common.h"

struct O { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual s32 f5(); };
struct V { O **b; };
struct S { u8 pad[0x48]; V *v; };

extern "C" {
s32 func_0015D8D4(S *);
s32 func_0015D9D8(S *);

s32 func_0015DA18(S *p)
{
    if (func_0015D8D4(p) == 0) {
        return 0;
    }
    V *v = p->v;
    s32 idx = func_0015D9D8(p);
    /* matching device: preserve the operand order of the indexed address. */
    O **slot;
    __asm__("addu %0,%1,%2" : "=r"(slot) : "r"(v->b), "r"(idx * 4));
    return (*slot)->f5();
}
}
