#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations; vf0 is the constant (0, 0, 0, 1). */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
register Vec unit asm("vf0");

namespace {

struct Matrix;

/* matching device: rows go through 128-bit integers, which do not alias the float fields. */
static inline s128 &quad(Vec &v) { return *(s128 *)&v; }
static inline s128 quad(const Vec &v) { return *(const s128 *)&v; }

}

extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359F44(Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, s128);
}

namespace {

/* Layouts inferred from the matrix calls and the field accesses. */
struct Matrix {
    Vec r[4];
    Matrix() { func_00441F40(this); }
    Matrix(const Matrix &m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; }
    Matrix(const Matrix *s, Vec &x, Vec &z)
    {
        x = s->r[0];
        quad(r[0]) = (s128)x;
        quad(r[1]) = quad(s->r[1]);
        z = s->r[2];
        quad(r[2]) = (s128)z;
        quad(r[3]) = quad(s->r[3]);
    }
    Matrix &operator=(const Matrix &m)
    {
        r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3];
        return *this;
    }
};
struct Buttons {
    u32 held;
    bool down(u32 mask) const { return (held & mask) != 0; }
};
struct Pad {
    u8 pad0[0x18];
    Buttons buttons;         /* 0x18 */
    s32 pad1C;
    f32 leftX, leftY;        /* 0x20 */
    f32 rightX, rightY;      /* 0x28 */
};
struct FreeCamera {
    u8 pad0[0x30];
    Vec eye;                 /* 0x30 */
    Vec target;              /* 0x40 */
    u8 pad50[0x30];
    f32 roll;                /* 0x80 */
    u8 pad84[0x10];
    f32 climb;               /* 0x94 */
};

}

extern "C" {
extern f32 D_00635488;
extern s32 D_0064943C;
extern Pad D_006496F8;
FreeCamera *func_0020BA94();
Matrix *func_002540C0(s32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Vec func_0044BD3C(f32, f32, f32, f32);
s128 func_0044C3C8(s128, f32);
}

namespace {

static inline s128 bits(Vec v) { return (s128)v; }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec addTo(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, b); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return d;
}

static inline Vec setY(u128 v, f32 y)
{
    Words lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline Vec makePoint(Vec v)
{
    Words hi;
    /* matching device: retain XYZ and set W to one. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(1.0f), "r"(v));
    hi = __builtin_mips5900_prot3w(hi);
    return (Vec)__builtin_mips5900_pcpyld((Pair)hi, (Pair)v);
}

static inline Vec transform(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, (Vec)quad(m.r[0]), v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)quad(m.r[1]), v, 2, v);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)quad(m.r[2]), v, 4, v);
    return __builtin_mips5900_vmaddbc(15, a, (Vec)quad(m.r[3]), v, 8, v);
}

static inline Matrix inverse(const Matrix &a, Vec &x, Vec &z)
{
    Matrix m;
    return Matrix(func_00359F44(&m, &a), x, z);
}

static inline Matrix fromQuat(s128 q)
{
    Matrix m;
    return Matrix(*func_00359E74(&m, q));
}

static inline Matrix rotateAxis(Vec axis, f32 angle)
{
    Matrix m;
    angle *= 0.5f;
    f32 s = func_0036DA14(angle);
    axis = scale(axis, s);
    f32 c = func_0036DBF4(angle);
    m = fromQuat(func_0044C3C8((s128)axis, c));
    return Matrix(m);
}

static inline Matrix rotateY(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    Vec x = (Vec)m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f);
    Vec y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    Vec z = func_0044BD3C(s, 0.0f, c, 0.0f);
    Vec w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0] = x;
    m.r[1] = y;
    m.r[2] = z;
    m.r[3] = w;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

}

/* Moves the free camera with the pad: sticks pan and turn it, the shoulder buttons roll it. */
extern "C" void func_00209BEC(FreeCamera *self)
{
    if (func_0020BA94() != self)
        return;

    Pad *pad = &D_006496F8;
    Buttons *buttons = &pad->buttons;
    Vec eye = makePoint(self->eye);
    Vec target = makePoint(self->target);
    s128 direction = bits(normalize(sub(target, eye)));

    f32 dt = D_00635488;
    f32 moveSpeed = dt * 120.0f;
    f32 yawSpeed = dt * 2.0943947f;
    f32 pitchSpeed = dt * 1.5707961f;
    f32 climbSpeed = dt * 150.0f;
    f32 rollSpeed = dt * 0.8726645f;

    Vec right, front;
    Matrix view = inverse(*func_002540C0(D_0064943C), right, front);
    Vec step = sub(scale(right, pad->leftX), scale(front, pad->leftY));
    Vec move = scale(setY((u128)step, 0.0f), moveSpeed);
    Matrix turn = rotateAxis(cross((Vec)direction, (Vec)m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f)), pad->rightY * pitchSpeed) * rotateY(-pad->rightX * yawSpeed);

    if (pad->buttons.held & 0x2000)
        self->climb = climbSpeed <? self->climb + climbSpeed * 0.03333333f;
    else if (pad->buttons.held & 0x4000)
        self->climb = -climbSpeed >? self->climb - climbSpeed * 0.03333333f;
    else
        self->climb = 0.0f;

    bool up = buttons->down(0x1000);
    bool left = buttons->down(0x8000);
    f32 roll;
    if (up && left) {
        roll = 0.0f;
    } else {
        roll = self->roll;
        if (left)
            roll -= rollSpeed;
        else if (up)
            roll += rollSpeed;
    }
    self->roll = roll;

    u128 zero = 0;
    Vec next = add(add(eye, move), setY(zero, self->climb));
    Vec ahead = normalize(transform(turn, (Vec)direction));
    self->eye = makePoint(next);
    /* matching device: build the sum in vf1. */
    register Vec reach asm("vf1") = addTo(next, scale(ahead, 1.4f));
    asm("" : "+j"(reach));
    self->target = makePoint(reach);
}
