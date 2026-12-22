#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Matrix_00260000 {
    v4sf r[3];
    u128 r3;
};

struct Pose_00260000 {
    u128 t;
    u128 q;
    v4sf s;
};

extern "C" {
s32 func_0025FF10(void *, void *, void *, f32);
void func_00359E74(Matrix_00260000 *m, u128 q);
s32 func_00260000(void *self, Matrix_00260000 *m, void *arg2, f32 argf0);
}

static inline u128 WithW(u128 p, f32 w)
{
    v4si t;
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(p)); /* matching device: asm helper (f32 bits into a GPR) */
    t = __builtin_mips5900_prot3w(t);
    return (u128)__builtin_mips5900_pcpyld((v2di)t, (v2di)p);
}

s32 func_00260000(void *self, Matrix_00260000 *m, void *arg2, f32 argf0)
{
    Pose_00260000 p;
    if (func_0025FF10(self, &p, arg2, argf0)) {
    func_00359E74(m, p.q);
    v4sf r0 = m->r[0];
    v4sf r1 = m->r[1];
    v4sf r2 = m->r[2];
    register v4sf sc asm("vf2") = p.s; /* matching device: register pin */
    m->r[0] = __builtin_mips5900_vmulbc(7, r0, sc, 1, r0);
    m->r[1] = __builtin_mips5900_vmulbc(7, r1, sc, 2, r1);
    m->r[2] = __builtin_mips5900_vmulbc(7, r2, sc, 4, r2);
    m->r3 = WithW(p.t, 1.0f);
    return 1;
    }
    return 0;
}
