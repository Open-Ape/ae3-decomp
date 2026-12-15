#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static inline v4si SetW(v4si v, f32 w)
{
    v4si t;
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (v4si)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}

typedef struct { u128 r[4]; } M;
typedef struct { u8 pad[0x20]; M m; u128 q60; } S;
typedef struct { v4si c; f32 r; } Sp;
s32 func_003C4230(v4si *, u128 *, M *);

s32 func_00242E1C(S *p, Sp *s) {
    struct { v4si c; u128 q; M m; } l;
    l.c = SetW(s->c, s->r);
    l.q = p->q60;
    l.m = p->m;
    return func_003C4230(&l.c, &l.q, &l.m) != 0;
}
