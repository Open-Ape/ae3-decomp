#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct { u128 r[4]; } M;
typedef struct { u8 pad[0x20]; M m; u128 q60; } S;
typedef struct { v4sf a, b; } Seg;
s32 func_003C4008(v4sf *, v4sf *, u128 *, M *);

s32 func_00242E84(S *p, Seg *s) {
    struct { v4sf a; v4sf d; u128 q; M m; } l;
    l.a = s->a;
    l.d = __builtin_mips5900_vsub(15, s->b, s->a, l.d);
    l.q = p->q60;
    l.m = p->m;
    return func_003C4008(&l.a, &l.d, &l.q, &l.m) != 0;
}
