/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
// func_00542F40: follows the first active shot of the camera's list (cut or one of three blend rates), shakes the view
// direction by a random rotation that weakens with the distance to the listener, and writes the view vectors.
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

struct Name {
    s128 lo, hi;
    Name() {}
    Name(const Name &o) : lo(o.lo), hi(o.hi) {}
};

struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    s128 r[4];
    Matrix() { func_00441F40(this); }
    Matrix(const Matrix &m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; }
};

/* Inferred from the blend, the shake and the view copies. */
struct Shot {
    Name name;
    Vec eye, target, up;
    u8 pad50[0x22];
    u16 flags;
    Shot *next;

    bool isActive() const
    {
        u16 bits = flags;
        return bits & 1;
    }
};
struct Camera {
    u8 pad0[0x30];
    s128 viewEye, viewTarget, viewUp;
    u8 pad60[0x60];
    Vec eye, target, up;
    u8 padF0[0x30];
    Vec listener;
    u8 pad130[4];
    s32 blend;
    u8 pad138[4];
    f32 shake;
    Shot *shots;
};
struct Random;

extern "C" {
extern Random D_00698E48;
extern const char D_006F90F8[];
Name func_0035AB88(const char *);
void func_005434C8(Camera *);
f32 func_004748AC(Vec, Vec);
f32 func_0036F548(Random *, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044C3C8(s128, f32);
Matrix *func_00359E74(Matrix *, s128);
}

static inline s128 bits(Vec v) { return (s128)v; }
static inline Vec asVec(s128 q) { return (Vec)q; }

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec scale(Vec a, f32 f)
{
    return __builtin_mips5900_vmulf(15, a, f, a);
}

static inline Vec products(Vec a, Vec b)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 low(Vec v)
{
    f32 f;
    /* matching device: read the packed low lane as a float. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* The reference keeps this length apart from the caller's zero test of the same length. */
static inline f32 inverseLength(const Vec &v)
{
    return __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, products(v, v), 1));
}

/* matching device: a macro keeps the squared length and the result in one variable. */
#define NORMALIZE(out, v) do { \
        out = __builtin_mips5900_vmul(15, v, v, out); \
        out = __builtin_mips5900_vaddbc(11, out, out, 2, out); \
        out = __builtin_mips5900_vaddbc(15, out, out, 4, out); \
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, out, 1)); \
        out = __builtin_mips5900_vmulf(15, v, inv, out); \
    } while (0)

static inline Vec unitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline s128 point(Vec v)
{
    s128 t = m2c_ee_ppacw_bits(1.0f, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(t), (s128)v);
}

/* 1 when both quadwords hold the same words. */
static inline s32 equalWords(s128 a, s128 b)
{
    s32 equal;
    /* matching device: reduce the packed comparison to one flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(equal) : "r"(m2c_ee_pceqw(a, b)));
    return equal;
}

static inline bool same(const Name &a, const Name &b)
{
    bool equal = false;
    if (equalWords(a.lo, b.lo))
        equal = equalWords(a.hi, b.hi) != 0;
    return equal;
}

static inline s128 axisTurn(Vec axis, f32 half)
{
    f32 s = func_0036DA14(half);
    Vec v = __builtin_mips5900_vmulf(15, axis, s, __builtin_mips5900_vpromotef(s));
    return func_0044C3C8((s128)v, func_0036DBF4(half));
}

static inline Matrix turnMatrix(s128 q)
{
    Matrix m;
    return Matrix(*func_00359E74(&m, q));
}

static inline Vec transform(const Matrix &m, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, asVec(m.r[0]), v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, asVec(m.r[1]), v, 2, v);
    t = __builtin_mips5900_vmaddbc(15, t, asVec(m.r[2]), v, 4, v);
    return __builtin_mips5900_vmaddbc(15, t, asVec(m.r[3]), v, 8, v);
}

static inline void follow(Camera *self, const Shot *shot, f32 rate)
{
    f32 keep = 1.0f - rate;
    self->eye = add(scale(self->eye, keep), scale(shot->eye, rate));
    self->target = add(scale(self->target, keep), scale(shot->target, rate));
    self->up = add(scale(self->up, keep), scale(shot->up, rate));
}

static inline f32 distance2(Vec a, Vec b)
{
    Vec d = sub(a, b);
    return func_004748AC(d, d);
}

static inline bool arrived(const Camera *self, const Shot *shot, f32 limit)
{
    bool near = false;
    if (distance2(self->eye, shot->eye) < limit && distance2(self->target, shot->target) < limit)
        near = true;
    return near;
}

extern "C" void func_00542F40(Camera *self)
{
    Shot *shot = self->shots;
    while (shot) {
        if (shot->isActive())
            break;
        shot = shot->next;
    }
    if (!shot)
        return;

    switch (self->blend) {
    case 0:
        *(s128 *)&self->eye = *(s128 *)&shot->eye;
        *(s128 *)&self->target = *(s128 *)&shot->target;
        *(s128 *)&self->up = *(s128 *)&shot->up;
        break;
    case 2:
        follow(self, shot, 0.2f);
        break;
    case 1:
        follow(self, shot, 0.2f);
        if (arrived(self, shot, 0.01f))
            self->blend = 0;
        break;
    case 3:
        follow(self, shot, 0.08f);
        if (arrived(self, shot, 0.1f))
            self->blend = 0;
        break;
    default:
        self->blend = 0;
        break;
    }

    if (same(shot->name, func_0035AB88(D_006F90F8)))
        func_005434C8(self);

    Vec view = sub(self->target, self->eye);
    s128 held = (s128)view;
    if (self->shake > 0.0f) {
        f32 x = func_0036F548(&D_00698E48, -1.0f, 1.0f);
        f32 y = func_0036F548(&D_00698E48, -1.0f, 1.0f);
        f32 z = func_0036F548(&D_00698E48, -1.0f, 1.0f);
        s128 axis = pack(x, y, z, 0.0f);
        if (low(products(asVec(axis), asVec(axis))) != 0.0f)
            axis = bits(scale(asVec(axis), inverseLength(asVec(axis))));
        Vec d = sub(self->eye, self->listener);
        f32 weight = func_004748AC(d, d);
        if (weight < 2500.0f) {
            weight = 1.0f;
        } else {
            weight -= 2500.0f;
            weight = 1.0f - weight * 0.0004f;
            weight = weight >? 0.1f;
        }
        Vec dir;
        NORMALIZE(dir, asVec(axis));
        Matrix turn = turnMatrix(axisTurn(dir, self->shake * weight * 0.00872664526f * 0.5f));
        view = transform(turn, (Vec)held);
        self->shake *= 0.88f;
        if (self->shake < 0.01f)
            self->shake = -1.0f;
    }
    self->target = add(view, self->eye);
    Vec back;
    Vec offset = sub(self->eye, self->target);
    NORMALIZE(back, offset);
    if (low(products(back, unitY())) > 0.999f)
        self->eye = sub(self->eye, (Vec)pack(0.0f, 0.0f, 0.01f, 0.0f));
    self->viewEye = point(self->eye);
    self->viewTarget = point(self->target);
    self->viewUp = (s128)self->up;
}
