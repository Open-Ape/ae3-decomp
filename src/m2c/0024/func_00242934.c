#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline v4si SetW(v4si v, f32 w)
{
    v4si t;
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (v4si)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}

typedef struct { v4si center; f32 radius; } Sphere;
s32 func_003C2160(v4si *, v4si *);

s32 func_00242934(void *object, Sphere *s) {
    v4si v[2];
    v[0] = SetW(s->center, s->radius);
    v[1] = *(v4si *)((u8 *)object + 0x20);
    return func_003C2160(&v[0], &v[1]) != 0;
}
