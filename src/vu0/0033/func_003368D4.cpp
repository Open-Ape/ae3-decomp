// Aims a searchlight: turns the target matrix by the yaw towards the actor and the clamped pitch, keeps its position,
// and derives the world position and the direction of the beam.
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 supplies the zero vector (vf0 - vf0). */
register Vec unit asm("vf0");

struct Vec4 { u128 q; };
struct Matrix { Vec4 r[4]; };

struct World { u8 pad[0x80]; Matrix matrix; };
struct Root { u8 pad[0xFC]; World *world; };
struct Holder { Root *root; };
struct Actor { u8 pad[0xE0]; u128 facing; };
struct Light {
    u8 pad[4];
    Holder *holder;
    u8 pad08[0x64];
    Actor *actor;
    u8 pad70[0x70];
    Vec position, direction;
    Matrix *target;
    u8 pad104[0x2C];
    f32 yaw;
    u8 pad134[0x18];
    f32 pitch;
};

extern "C" {
s32 func_00344644(Actor *, Holder *, s32);
f32 func_00359E48(u128);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
u128 func_0044BD3C(f32, f32, f32, f32);
}

static inline f32 truncate(f32 value)
{
    f32 result;
    /* matching device: round to a whole number without leaving the FPU. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(result) : "f"(value));
    return result;
}

static inline f32 reduce(f32 value, f32 period)
{
    return value - truncate(value / period) * period;
}

/* Wraps an angle to [-pi, pi]. */
static inline f32 wrap(f32 angle)
{
    if (angle < 0.0f)
        return reduce(angle - 3.1415927f, 6.2831855f) + 3.1415927f;
    return reduce(angle + 3.1415927f, 6.2831855f) - 3.1415927f;
}

static inline u128 pack(f32 x, f32 y)
{
    u128 r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline u128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = pack(x, y);
    u128 zw = pack(z, w);
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* matching device: convert each packed row inline to preserve the matrix store order. */
static inline Vec row(u128 a) { return (Vec)a; }

static inline Vec transform(const World &world, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, row(world.matrix.r[0].q), v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, row(world.matrix.r[1].q), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, row(world.matrix.r[2].q), v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, row(world.matrix.r[3].q), v, 8, v);
}

static inline Matrix rotateZ(f32 angle)
{
    Matrix m;
    func_00441F40(&m);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 r0 = vec4(c, s, 0.0f, 0.0f);
    u128 r1 = func_0044BD3C(-s, c, 0.0f, 0.0f);
    u128 r2 = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix rotateY(f32 angle)
{
    Matrix m;
    func_00441F40(&m);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 r0 = vec4(c, 0.0f, -s, 0.0f);
    u128 r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 r2 = func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

static inline f32 clamp(f32 v, f32 low, f32 high)
{
    /* matching device: the EE max and min instructions, one after the other in the same register. */
    asm("max.s %0,%0,%1" : "+f"(v) : "f"(low));
    asm("min.s %0,%0,%1" : "+f"(v) : "f"(high));
    return v;
}

extern "C" void func_003368D4(Light *self)
{
    Holder *holder = self->holder;
    func_00344644(self->actor, holder, 8);
    World *world = self->holder->root->world;
    f32 yaw = self->yaw;
    yaw = wrap(yaw - func_00359E48(self->actor->facing));
    f32 pitch = clamp(self->pitch, -0.523598671f, 1.04719734f);
    Matrix turn = rotateZ(yaw) * rotateY(pitch);
    Matrix *target = self->target;
    target->r[0] = turn.r[0];
    target->r[1] = turn.r[1];
    target->r[2] = turn.r[2];
    self->position = transform(*world, (Vec)target->r[3].q);
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    self->direction = transform(*world, __builtin_mips5900_vsub(15, zero, (Vec)turn.r[0].q, zero));
}
