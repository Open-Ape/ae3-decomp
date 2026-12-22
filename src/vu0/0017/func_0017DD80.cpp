/* matching device: -mvu0-use-vf1-vf31 for the scale matrices. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous row (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix {
    u128 row[4];
    Matrix();
};

extern "C" u128 func_0044BD3C(f32, f32, f32, f32);

static inline Matrix Scale(f32 k)
{
    Matrix m;
    Vec v = (Vec)func_0044BD3C(k, k, k, 0.0f);
    m.row[0] = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[3] = (u128)unit;
    return Matrix(m);
}

/* matching device: replace the W lane with one while preserving XYZ. */
static inline u128 Point(u128 v)
{
    s128 high = m2c_ee_ppacw_bits(1.0f, v);
    return (u128)m2c_ee_pcpyld(m2c_ee_prot3w(high), (s128)v);
}

static inline Matrix Identity()
{
    Matrix m;
    s128 w = m2c_ee_pcpyud((s128)0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, (s128)0);
    s128 x = m2c_ee_prot3w(y);
    m.row[3] = w;
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = m2c_ee_prot3w(x);
    return Matrix(m);
}

/* Inferred from the effect updates. */
struct Effect { char id[4]; };
struct Emitter {
    u128 position;
    s32 state;
    f32 scale;
    f32 size;
    f32 delay;
    u8 pad20[4];
    Effect ring;
    Effect core;
};

extern "C" s32 func_0018BFA4(Effect *, const Matrix *);

extern "C" void func_0017DD80(Emitter *self)
{
    if (self->state) {
        Matrix m;
        m = Scale(self->scale);
        m.row[3] = Point(self->position);
        func_0018BFA4(&self->ring, &m);
        if (self->state != 3) {
            m = Identity();
            m.row[3] = Point(self->position);
            func_0018BFA4(&self->core, &m);
        }
    }
}
