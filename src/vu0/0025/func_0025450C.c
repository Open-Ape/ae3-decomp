#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

static inline f32 GetZ(v4sf v)
{
    v2di z = __builtin_mips5900_pcpyud((v2di)v, (v2di)(__int128_t)0);
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(z));
    return f;
}
register v4sf vz asm("vf0");

typedef struct { v4sf r[4]; } M;
typedef struct { u8 pad[0xE0]; M m; } T;
typedef struct { u8 pad[4]; T *f4; } S;

f32 func_0025450C(S *p, v4sf v) {
    M m;
    v4sf t, o;
    T *q = p->f4;
    m.r[0] = q->m.r[0];
    t = __builtin_mips5900_vmulbc(15, m.r[0], v, 1, t);
    m.r[1] = q->m.r[1];
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], v, 2, t);
    m.r[2] = q->m.r[2];
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], v, 4, t);
    m.r[3] = q->m.r[3];
    o = __builtin_mips5900_vmaddbc(15, t, m.r[3], vz, 8, o);
    return GetZ(o);
}
