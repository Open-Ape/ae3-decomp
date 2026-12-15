#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
struct L { v4si a; v4si b; };
struct M { v4si r[4]; };
struct A;
struct O { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual s32 f7(A *, s32); };
struct A { s32 h0; O *o; };
struct S { u8 pad[8]; void *h8; u8 pad2[0x2E4]; u8 a2F0[4]; };

extern "C" {
extern L D_006D0280;
void func_00277E6C(M *, void *, L *);
void func_0018BFA4(void *, M *);
void func_002782E0(void *);

s32 func_001889CC(S *p, A *a)
{
    a->o->f7(a, a->h0);
    if (p->h8 != NULL) {
        M m;
        L l = D_006D0280;
        func_00277E6C(&m, p->h8, &l);
        func_0018BFA4(p->a2F0, &m);
        func_002782E0(p->h8);
    }
    return 0;
}
}
