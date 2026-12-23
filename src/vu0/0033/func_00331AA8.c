#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

typedef struct { f32 f0, f4; u8 pad[8]; u128 q10; } S;
extern f32 D_00635488;
u128 func_003319C8(S *, f32);

static inline f32 MinS(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }

v4sf func_00331AA8(S *p) {
    u128 old = p->q10;
    u128 v;
    v4sf r;
    p->f0 = MinS(p->f0 + D_00635488, p->f4);
    v = func_003319C8(p, p->f0);
    p->q10 = v;
    return __builtin_mips5900_vsub(15, (v4sf)v, (v4sf)old, r);
}
