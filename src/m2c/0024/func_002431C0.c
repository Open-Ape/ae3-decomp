#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

static inline v4si SetW(v4si v, f32 w)
{
    v4si t;
    /* matching device: pack the two low words. */
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (v4si)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}

typedef struct { v4si center; f32 radius; } Sphere;
s32 func_003C28D8(void *, void *, void *);

s32 func_002431C0(void *object, Sphere *s) {
    struct { u128 p; u128 q; v4si c; } t;
    v4si c = s->center;
    /* matching device: preserve the neighboring load and store order. */
    __asm__("" : "+r"(c) : : "memory");
    t.p = *(u128 *)((u8 *)object + 0x20);
    t.q = *(u128 *)((u8 *)object + 0x30);
    t.c = SetW(c, s->radius);
    return func_003C28D8(&t.p, &t.q, &t.c) != 0;
}
