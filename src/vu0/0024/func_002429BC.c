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

typedef struct { v4si a; v4sf b; f32 r; } Seg;
s32 func_003C22F0(void *, void *, void *);

s32 func_002429BC(void *object, Seg *s) {
    struct { u128 p; v4si c; v4sf d; } t;
    v4si a = s->a;
    t.p = *(u128 *)((u8 *)object + 0x20);
    t.c = SetW(a, s->r);
    t.d = __builtin_mips5900_vsub(15, s->b, (v4sf)a, t.d);
    return func_003C22F0(&t.p, &t.c, &t.d) != 0;
}
