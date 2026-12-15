#include "common.h"

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct E {
    u128 a;
    u128 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    E(const u128 &a_, const u128 &b_, s32 c_) : a(a_), b(b_), c(c_), d(0), e(0), f(0) {}
};

struct P {
    s32 f0;
    E *arr;
    s32 count;
};

extern "C" E *func_0023A194(P *p, const u128 &a, const u128 &b, s32 c)
{
    s32 n = p->count;
    E *e = new (&p->arr[n]) E(a, b, c);
    p->count = n + 1;
    return e;
}
