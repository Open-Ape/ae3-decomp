#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

static inline v4sf Normalize(v4sf v)
{
    v4sf l;
    l = __builtin_mips5900_vmul(15, v, v, l);
    l = __builtin_mips5900_vaddbc(11, l, l, 2, l);
    l = __builtin_mips5900_vaddbc(15, l, l, 4, l);
    return __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, l, 1)), v);
}

typedef struct { u8 pad[0xC0]; v4sf qC0; f32 fD0; } T;
typedef struct { T *t; } S;
v4sf func_00359D08(void);

void func_00354A18(S *p, f32 f) {
    T *t = p->t;
    v4sf n = Normalize(func_00359D08());
    p->t->fD0 = f;
    t->qC0 = n;
}
