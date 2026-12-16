#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
struct Name { v4si a, b; };
struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};
struct A;
struct O { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual s32 f7(A *, s32); };
struct A { s32 h0; O *o; };
struct S { u8 pad[8]; void *h8; u8 pad2[0x2E4]; u8 a2F0[4]; };

extern "C" {
extern Name D_006D0280;
Matrix_00277E6C func_00277E6C(void *, const Name &);
void func_0018BFA4(void *, Matrix_00277E6C *);
void func_002782E0(void *);

s32 func_001889CC(S *p, A *a)
{
    a->o->f7(a, a->h0);
    if (p->h8 != NULL) {
        Matrix_00277E6C m = func_00277E6C(p->h8, Name(D_006D0280));
        func_0018BFA4(p->a2F0, &m);
        func_002782E0(p->h8);
    }
    return 0;
}
}
