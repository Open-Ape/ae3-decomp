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
typedef struct { u8 pad[0x20]; M m; u128 v60; } S;
typedef struct { v4si p; v4sf q; f32 w; } X;
s32 func_003C41E8(v4si *, v4sf *, u128 *, M *);

s32 func_00242EEC(S *s, X *x) {
    struct { v4si a; v4sf d; u128 c; M m; } t;
    v4si pv = x->p;
    t.a = SetW(pv, x->w);
    t.d = __builtin_mips5900_vsub(15, x->q, (v4sf)pv, t.d);
    t.c = s->v60;
    t.m = s->m;
    return func_003C41E8(&t.a, &t.d, &t.c, &t.m) != 0;
}
