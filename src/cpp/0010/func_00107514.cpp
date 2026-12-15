#include "common.h"

struct O { virtual void f0(); virtual void f1(); virtual void f2(); virtual s32 f3(); };
struct H {
    O *p;
    ~H() { if (p != 0) p->f1(); }
};
extern "C" {
s32 func_0025F0CC(s32);
s32 func_0025F14C(s32, s32);
void *_Znwj(u32);
void _ZdlPv(void *);
void func_0025F5DC(H *, s32);

s32 func_00107514(s32 a)
{
    s32 r = func_0025F14C(func_0025F0CC(a), a);
    H *h = (H *)_Znwj(4);
    s32 res;
    func_0025F5DC(h, r);
    res = h->p->f3();
    delete h;
    return res;
}
}
