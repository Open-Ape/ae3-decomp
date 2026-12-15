#include "common.h"

typedef struct { s32 h0; s32 h4; s32 h8; } T;
typedef struct { void *vt; T *t; } S;
typedef struct { u8 x; } A;
extern u8 D_006A5EB8[];
void *_Znwj(u32);
void func_0049F1AC(T *, A *);
void func_0049F1EC(T *, s32, s32);

void func_0016618C(S *p) {
    A a;
    T *t;
    p->vt = D_006A5EB8;
    t = _Znwj(12);
    func_0049F1AC(t, &a);
    {
        s32 e = t->h4;
        func_0049F1EC(t, t->h0, e);
    }
    p->t = t;
}
