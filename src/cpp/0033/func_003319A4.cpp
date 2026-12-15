#include "common.h"

/* matching device: min.s helper, as in func_00390908 */
static inline f32 fmin_asm(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=&f"(r) : "f"(a), "f"(b)); return r; }

typedef int v4si_3319A4 __attribute__((vector_size(16)));

struct S_3319A4 {
    f32 f0;
    f32 f4;
    s32 f8;
    s32 fC;
    v4si_3319A4 f10;
    v4si_3319A4 f20;
    v4si_3319A4 f30;
};

extern "C" void func_003319A4(S_3319A4 *p, v4si_3319A4 v, s32 n, f32 t) {
    p->f8 = n;
    p->f20 = p->f10;
    p->f30 = v;
    p->f0 = fmin_asm(0.0f, t);
    __asm__ volatile("" ::: "memory"); /* matching device: barrier */
    p->f4 = t;
}
