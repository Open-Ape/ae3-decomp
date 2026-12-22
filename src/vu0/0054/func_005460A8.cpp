/* Counts down an effect and, each time it runs out, throws one piece in a random upward direction. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: VU0 constant register */
register Vec unit asm("vf0");

struct Name { s128 q[2]; };
struct Matrix { s128 x, y, z, w; };

struct Self {
    u8 pad[0x60];
    s128 position;      /* 60 */
    Vec offset;         /* 70 */
    u8 pad80[4];
    f32 minimum;        /* 84 */
    f32 maximum;        /* 88 */
    f32 interval;       /* 8C */
    f32 timer;          /* 90 */
};

extern "C" {
extern f32 D_00635488;
extern u8 D_00698E48[];
extern const char D_006FA1F8[], D_006FA208[];
s32 func_002EB150() throw();
void func_00441F40(Matrix *) throw();
f32 func_0036F548(void *, f32, f32) throw();
f32 func_0036DA14(f32) throw();
f32 func_0036DBF4(f32) throw();
s128 func_0044C3C8(Vec, f32) throw();
void func_00359E74(Matrix *, s128) throw();
Name func_0035AB88(const char *) throw();
void func_002C4048(const Name &, const char *, Self *, const Matrix &, Vec, f32) throw();
void func_005460A8(Self *self);
}
static inline Vec scale(Vec a, f32 f) { return __builtin_mips5900_vmulf(15, a, f, a); }

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    /* matching device: the result is written over the squared length, which keeps both in one register. */
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* matching device: ppacw takes the float bits, X and Y first. */
static inline Vec vector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return (Vec)m2c_ee_ppacw(zw, xy);
}

static inline s128 rotation(Vec axis, f32 angle)
{
    f32 half = angle * 0.5f;
    Vec v = scale(axis, func_0036DA14(half));
    return func_0044C3C8(v, func_0036DBF4(half));
}

static inline Vec transform(const Matrix &m, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, (Vec)m.x, v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.y, v, 2, v);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.z, v, 4, v);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.w, v, 8, v);
}

/* matching device: one variable holds each row in turn, from the last row back to the first. */
static inline void identity(Matrix &m)
{
    s128 zero = 0;
    s128 row = m2c_ee_pcpyud(zero, m2c_ee_prot3w((s128)unit));
    m.w = row;
    row = m2c_ee_pcpyud(row, zero);
    m.y = row;
    row = m2c_ee_prot3w(row);
    m.x = row;
    m.z = m2c_ee_prot3w(row);
}

void func_005460A8(Self *self)
{
    if (func_002EB150() == 2) {
        self->timer -= D_00635488;
        if (self->timer < 0.0f) {
            Matrix m;
            self->timer = self->interval;
            func_00441F40(&m);
            f32 angle = func_0036F548(D_00698E48, 0.0f, 1.0f) * 0.01745329f;
            f32 speed = func_0036F548(D_00698E48, self->minimum, self->maximum);
            Vec axis = normalized(vector(func_0036F548(D_00698E48, -1.0f, 1.0f), func_0036F548(D_00698E48, -1.0f, 1.0f),
                                         func_0036F548(D_00698E48, -1.0f, 1.0f), 0.0f));
            func_00359E74(&m, rotation(axis, angle));
            Vec direction = transform(m, self->offset);
            identity(m);
            m.w = self->position;
            func_002C4048(func_0035AB88(D_006FA1F8), D_006FA208, self, m, scale(direction, speed), 2.0f);
        }
    }
}
