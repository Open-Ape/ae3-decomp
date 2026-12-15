#include "common.h"

template <class T> static inline void Swap(T &a, T &b) { T t = a; a = b; b = t; }

struct V { s32 *b; s32 *e; s32 *c; };

extern "C" {
void func_0049B0DC(s32 **, s32 **);
void func_0049B0BC(s32 *, s32);

void func_0015A75C(V **p)
{
    /* matching device: unused second vector local, reserves the retail 32-byte stack area */
    V t, u;
    t.b = 0;
    t.e = 0;
    t.c = 0;
    V *v = *p;
    Swap(t.b, v->b);
    Swap(t.e, v->e);
    func_0049B0DC(&t.c, &v->c);
    func_0049B0BC(t.b, t.c - t.b);
}
}
