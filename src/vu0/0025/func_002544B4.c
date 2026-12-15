#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

typedef struct { v4sf r[4]; } M;
typedef struct { u8 pad[0x260]; M m; } T;
typedef struct { u8 pad[4]; T *f4; } S;

v4sf func_002544B4(S *p, v4sf v) {
    M m;
    v4sf t, o, r;
    T *q = p->f4;
    m.r[0] = q->m.r[0];
    t = __builtin_mips5900_vmulbc(15, m.r[0], v, 1, t);
    m.r[1] = q->m.r[1];
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], v, 2, t);
    m.r[2] = q->m.r[2];
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], v, 4, t);
    m.r[3] = q->m.r[3];
    o = __builtin_mips5900_vmaddbc(15, t, m.r[3], vz, 8, o);
    r = __builtin_mips5900_vmul(8, vz, o, r);
    return __builtin_mips5900_vmulf(7, o, __builtin_mips5900_vwaitq(__builtin_mips5900_vdiv(vz, 8, o, 8)), r);
}
