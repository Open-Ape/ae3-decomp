#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

typedef struct { u8 pad[0xA0]; v4sf fA0; v4sf fB0; } S;
extern S *D_006302D0;

void func_0010F8F4(f32 dist) {
    S *s = D_006302D0;
    register v4sf d asm("vf1") = s->fB0; /* matching device: register pin */
    register v4sf a asm("vf2") = s->fA0; /* matching device: register pin */
    register v4sf l asm("vf4"); /* matching device: register pin */
    d = __builtin_mips5900_vsub(15, d, a, d);
    l = __builtin_mips5900_vmul(15, d, d, l);
    l = __builtin_mips5900_vaddbc(11, l, l, 2, l);
    l = __builtin_mips5900_vaddbc(15, l, l, 4, l);
    /* matching device: reciprocal length and scale as one asm with pinned operands (unit vector vf4) */
    __asm__("vrsqrt Q,$vf0w,%1x\n\tvwaitq\n\tvmulq.xyzw %0,%2,Q" : "=j"(l) : "j"(l), "j"(d));
    d = __builtin_mips5900_vmulf(15, l, dist, d);
    /* matching device: the add as an asm with pinned operands (sum vf2) */
    __asm__("vadd.xyzw %0,%1,%2" : "=j"(a) : "j"(a), "j"(d));
    s->fB0 = a;
}
