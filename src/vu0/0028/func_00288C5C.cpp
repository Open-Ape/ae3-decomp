#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations; vf0 is the constant (0, 0, 0, 1). */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: name the constant register directly. */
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
    Matrix(const Matrix &m) { quad(r[0]) = quad(m.r[0]); quad(r[1]) = quad(m.r[1]); quad(r[2]) = quad(m.r[2]); quad(r[3]) = quad(m.r[3]); }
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
        quad(r[0]) = quad(m.r[0]); quad(r[1]) = quad(m.r[1]); quad(r[2]) = quad(m.r[2]); quad(r[3]) = quad(m.r[3]);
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
};

}

extern "C" {
extern s32 D_0064943C;
extern Pad D_006496F8;
FreeCamera *func_0020BA94();
Matrix *func_002540C0(s32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_0044C3C8(s128, f32);
}

namespace {

static inline s128 pack(f32 x, f32 y)
{
    s128 v;
    /* matching device: pack the two words without converting the floats. */
    asm("ppacw %0,%1,%2" : "=r"(v) : "r"(y), "r"(x));
    return v;
}
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = pack(x, y); s128 zw = pack(z, w); return m2c_ee_ppacw(zw, xy);
}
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
    s128 x = vec4(c, 0.0f, -s, 0.0f);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    quad(m.r[0]) = x;
    quad(m.r[1]) = y;
    quad(m.r[2]) = z;
    quad(m.r[3]) = w;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

}

/* Moves the free camera at a fixed speed: sticks pan and turn it, the shoulder buttons raise and lower it. */
extern "C" void func_00288C5C(FreeCamera *self)
{
    if (func_0020BA94() != self)
        return;

    Pad *pad = &D_006496F8;
    Vec eye = makePoint((Vec)quad(self->eye));
    Vec target = makePoint((Vec)quad(self->target));
    Vec ray = normalize(sub(target, eye));
    s128 direction;
    Vec right, front;
    /* matching device: the inverse is written in the argument so that its temporary gets the right stack slot. */
    Matrix view(({
        const Matrix *a = func_002540C0(D_0064943C);
        Matrix m;
        /* matching device: fixed argument registers for the call; the empty asm lines order the
           copy of the ray and the two arguments between the constructor and the call. */
        register Matrix *out asm("$4") = &m;
        register const Matrix *in asm("$5") = a;
        asm("" : "+r"(in), "=r"(direction));
        direction = (s128)ray;
        /* matching device: hold the call until the copy above is done. */
        asm("" : "+r"(in));
        func_00359F44(out, in);
    }), right, front);
    Vec step = sub(scale(right, pad->leftX), scale(front, pad->leftY));
    Vec move = scale(normalize(setY((u128)step, 0.0f)), 2.0f);
    Matrix turn = rotateAxis(cross(ray, (Vec)vec4(0.0f, 1.0f, 0.0f, 0.0f)), pad->rightY * 0.02617993578f) * rotateY(-pad->rightX * 0.03490658104f);

    f32 climb = pad->buttons.down(0x2000) ? 2.5f : pad->buttons.down(0x4000) ? -2.5f : 0.0f;
    u128 zero = 0;
    Vec next = add(add(eye, move), setY(zero, climb));
    /* matching device: extra uses of the step and the camera set which values get saved registers. */
    asm("" : "+j"(next) : "X"(move), "r"(self));
    asm("" : "+r"(self));
    Vec ahead = normalize(transform(turn, (Vec)direction));
    self->eye = makePoint(next);
    /* matching device: build the sum in vf1. */
    register Vec reach asm("vf1") = addTo(next, scale(ahead, 1.4f));
    asm("" : "+j"(reach));
    self->target = makePoint(reach);
}
