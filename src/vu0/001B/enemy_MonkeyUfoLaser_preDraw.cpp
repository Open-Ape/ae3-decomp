/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant lanes. */
register Vec unit asm("vf0");

union Row {
    Vec v;
    s128 q;
};
struct Matrix { Row x, y, z, w; };
struct Temporary {
    Row r[4];
    Temporary() {}
};
struct Model { u8 pad[0x30]; bool visible; };
struct Beam {
    s128 start, end;
    void *unk20;
    Model *model;
    bool visible;
};

extern "C" {
void Matrix_construct(Matrix *);
s32 Model_setMatrix(Model *, const Matrix *);
}

/* A scale matrix: each row keeps one lane of the scale. */
static inline Matrix Scale(s128 scale)
{
    Matrix result;
    Temporary m;
    Matrix_construct((Matrix *)&m);
    Vec v = (Vec)scale;
    Vec z = __builtin_mips5900_vsub(11, v, v, v);
    Vec y = __builtin_mips5900_vsub(13, v, v, v);
    v = __builtin_mips5900_vsub(14, v, v, v);
    m.r[0].v = v;
    result.z.q = (s128)z;
    result.x.v = v;
    result.w.q = (s128)unit;
    m.r[1].q = (s128)y;
    /* matching device: store the last row of the temporary after the X row of the result. */
    asm("" : "=m"(m.r[3]) : "m"(result.x));
    m.r[3].q = (s128)unit;
    result.y.q = (s128)y;
    m.r[2].q = (s128)z;
    return result;
}

static inline Vec UnitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

/* The X, Y and Z of a vector with a new W. */
static inline s128 WithW(Vec v, f32 w)
{
    /* The packed helper inserts W next to the unchanged Z lane. */
    s128 bits = (s128)v;
    s128 zw = m2c_ee_ppacw_bits(w, bits);
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), bits);
}

static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec Normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, q, d);
}

/* Places the beam model at its start, with Z along a tenth of its length, or hides it. */
extern "C" void enemy_MonkeyUfoLaser_preDraw(Beam *self)
{
    if (self->visible) {
        self->model->visible = true;
        Matrix m = Scale(m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 0.0f));
        s128 up = WithW(UnitY(), 0.0f);
        m.y.q = up;
        s128 start = self->start;
        Vec end = (Vec)self->end;
        Vec length = __builtin_mips5900_vsub(15, end, (Vec)start, unit);
        s128 dir = WithW(__builtin_mips5900_vmulf(15, length, 0.1f, unit), 0.0f);
        m.z.q = dir;
        Vec side = (Vec)WithW(Normalize(Cross((Vec)up, (Vec)dir)), 0.0f);
        m.x.q = (s128)side;
        m.y.q = WithW(Normalize(Cross(side, (Vec)dir)), 0.0f);
        m.w.q = WithW((Vec)start, 1.0f);
        Model_setMatrix(self->model, &m);
    } else {
        self->model->visible = false;
    }
}
