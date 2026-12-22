#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the reciprocal square roots. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    Vec x, y, z, w;
    Matrix() { func_00441F40(this); }
};

/* Layout inferred from the field accesses. */
struct Body { Vec rotation, position; };
struct Target { u8 pad0[0x30]; Vec position; };
struct Vehicle {
    u8 pad0[0x7C0];
    Body body;
    u8 pad7E0[0x1B8];
    Target *target;
};

extern "C" {
void func_003A02D8(const Body *, Matrix *);
Vec func_0044C3C8(Vec, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
}

static inline f32 low(Vec v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline Vec products(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return d;
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* A reference to one lane of a quaternion. */
struct Lane {
    Vec *const row;
    const s32 index;
    Lane(Vec *r, s32 i) : row(r), index(i) {}
    operator f32() const
    {
        u128 t;
        /* matching device: keep the shift latency before extracting a lane. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(*row));
        f32 f;
        /* matching device: read the low word as a scalar. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(t));
        return f;
    }
};

struct Quat {
    Vec v;
    Lane operator[](s32 i) { return Lane(&v, i); }
};

/* matching device: always_inline keeps the constant packs in the caller. */
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w) __attribute__((always_inline));
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Rotation taking the unit vector a to the unit vector b. */
static inline Vec between(Vec a, Vec b)
{
    f32 d = low(products(a, b)) + 1.0f;
    f32 len = __builtin_sqrtf(d + d);
    Vec axis = cross(a, b);
    return func_0044C3C8(__builtin_mips5900_vmulf(15, axis, 1.0f / len, axis), len * 0.5f);
}

static inline Vec axisAngle(s128 axis, f32 half)
{
    f32 sine = func_0036DA14(half);
    Vec v = (Vec)axis;
    Vec xyz = __builtin_mips5900_vmulf(15, v, sine, v);
    return func_0044C3C8(xyz, func_0036DBF4(half));
}

/* Quaternion product, the inline form of func_0044C3DC. */
static inline Vec compose(Vec a_, Vec b)
{
    /* matching device: hold the first operand in vf1, as func_0044C3DC pins its operands. */
    register Vec a asm("vf1") = a_;
    Vec m, r, t;
    r = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    m = __builtin_mips5900_vmul(15, a, b, m);
    r = __builtin_mips5900_vmaddbc(15,
        __builtin_mips5900_vmaddbc(15, __builtin_mips5900_vmulbc(15, b, a, 8, b), a, b, 8, a), r, unit, 8, r);
    t = __builtin_mips5900_vsubbc(15, m, m, 1, t);
    t = __builtin_mips5900_vmsubbc(15, t, unit, m, 2, t);
    r = __builtin_mips5900_vmsubbc(8, t, unit, m, 4, r);
    return r;
}

static inline bool above(f32 a, f32 b) { return a > b; }
static inline bool below(f32 a, f32 b) { return a < b; }

extern "C" void func_0039CACC(Vehicle *self)
{
    Matrix m;
    Vec to = normalized(sub(self->target->position, self->body.position));
    func_003A02D8(&self->body, &m);
    Quat q;
    q.v = between(normalized(m.z), to);
    if (above(q[1], func_0036DA14(0.03490657359f)))
        q.v = axisAngle(vec4(0.0f, 1.0f, 0.0f, 0.0f), 0.03490657359f);
    else if (below(q[1], -func_0036DA14(0.03490657359f)))
        q.v = axisAngle(vec4(0.0f, 1.0f, 0.0f, 0.0f), -0.03490657359f);
    self->body.rotation = compose(q.v, self->body.rotation);
}
