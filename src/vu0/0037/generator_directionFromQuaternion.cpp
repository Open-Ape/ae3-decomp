#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* matching device: use the constant vector register for the unit axis. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }

struct Matrix {
    v4sf r[4];
    Matrix();
};

extern "C" {
const Matrix *Matrix_fromQuaternion(Matrix *m, u128 v);
u128 generator_directionFromQuaternion(u128 v);
}

struct M4 {
    v4sf r[4];
};

static inline v4sf Apply(const M4 &m, v4sf p)
{
    v4sf t;
    t = __builtin_mips5900_vmulbc(15, m.r[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.r[3], p, 8, t);
}

/* Turns a rotation into the direction that it faces; used for the monkey that a generator makes. */
u128 generator_directionFromQuaternion(u128 v)
{
    M4 c;
    Matrix m;
    const Matrix *p = Matrix_fromQuaternion(&m, v);
    v4sf d;
    c.r[0] = p->r[0];
    c.r[1] = p->r[1];
    c.r[2] = p->r[2];
    c.r[3] = p->r[3];
    d = __builtin_mips5900_vsub(11, vz, vz, d);
    d = __builtin_mips5900_vaddbc(4, vz, vz, 8, d);
    return Q(Apply(c, d));
}
