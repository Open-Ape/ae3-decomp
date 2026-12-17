#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: pack the new W component */
static inline v4si SetW(v4si v, f32 w)
{
    v4si t;
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (v4si)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}

typedef struct { v4sf q0; v4sf q10; } E;
typedef struct { E e[3]; v4sf q60; v4sf q70; } S;

void func_00184B8C(S *a, S *b) {
    s32 i;
    for (i = 0; i < 3; i++) {
        register v4sf bo asm("vf4") = b->q60; /* matching device: register pin */
        register v4sf ao asm("vf3") = a->q60; /* matching device: register pin */
        register v4sf y asm("vf1") = a->e[i].q0; /* matching device: register pin */
        register v4sf x asm("vf2") = b->e[i].q0; /* matching device: register pin */
        x = __builtin_mips5900_vadd(15, x, bo, x);

        y = __builtin_mips5900_vadd(15, y, ao, y);
        /* matching device: subtract the offset sums in vf2. */
        __asm__("vsub.xyzw %0,%0,%1" : "+j"(x) : "j"(y));
        a->e[i].q10 = x;
        *(u128 *)&a->e[i].q0 = *(u128 *)&b->e[i].q0;
    }
    *(u128 *)&a->q70 = *(u128 *)&a->q60;
    *(v4si *)&a->q60 = SetW(*(v4si *)&b->q60, 1.0f);
}
