/* Moves a swinging object. The pivot slides from one end of a line to the other, the object keeps a distance of 2 from
   it in the plane across the line, and its matrix turns the Z axis back to the pivot. Names are inferred. */
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register v4sf unit asm("vf0");

static inline v4sf F(s128 q) { return (v4sf)q; }
static inline s128 Q(v4sf v) { return (s128)v; }

struct Matrix {
    s128 row[4];
    Matrix() {}
    Matrix(const Matrix &m) { row[0] = m.row[0]; row[1] = m.row[1]; row[2] = m.row[2]; row[3] = m.row[3]; }
};

/* A translation copies its rows one by one, so its register values are stored twice. */
struct Translation {
    v2di x, y, z;
    v4sf w;
    Translation() {}
    Translation(const Translation &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* The layout is shared with the caller BarEntity_onTouch. */
struct Swing {
    f32 value;
    s128 from;
    v4sf to, current;
    Matrix matrix;
};

extern "C" {
void Matrix_construct(void *);
void *Matrix_multiply(void *, const void *, const void *);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
s128 simd_withW(s128, f32);
f32 fastSin(f32);
f32 fastCos(f32);
v4sf BarPart_moveTo(Swing *, f32, f32);
}

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack two scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: the same for the upper pair. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline s128 SetW(s128 v, f32 w)
{
    v4si t;
    /* matching device: join the new W with the original Z. */
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    return (s128)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(t), (v2di)v);
}

static inline v4sf Add(v4sf a, v4sf b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline v4sf Sub(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline v4sf Mul(v4sf a, f32 b) { return __builtin_mips5900_vmulf(15, a, b, a); }

static inline v4sf Cross(v4sf a, v4sf b)
{
    v4sf acc = __builtin_mips5900_vopmula(a, b);
    return __builtin_mips5900_vopmsub(acc, b, a);
}

static inline v4sf Dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

/* The unit vector replaces the squared length. */
static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* matching device: move the low word of a quadword to a float register. */
static inline f32 GetX(v4sf v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline v4sf Transform(const Matrix &m, v4sf p)
{
    v4sf t = p;
    t = __builtin_mips5900_vmulbc(15, F(m.row[0]), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.row[1]), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.row[2]), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.row[3]), p, 8, t);
}

/* The quaternion that turns one unit direction into another. */
static inline s128 Arc(v4sf from, v4sf to)
{
    v4sf axis = Cross(from, to);
    f32 s = GetX(Dot(from, to)) + 1.0f;
    s = __builtin_sqrtf(s + s);
    axis = Mul(axis, 1.0f / s);
    return SetW((s128)axis, s * 0.5f);
}

/* The same quaternion with W set by a call. */
static inline s128 ArcCall(v4sf from, v4sf to)
{
    v4sf axis = Cross(from, to);
    f32 s = GetX(Dot(from, to)) + 1.0f;
    s = __builtin_sqrtf(s + s);
    axis = Mul(axis, 1.0f / s);
    return simd_withW((s128)axis, s * 0.5f);
}

static inline Matrix Rotation(s128 q)
{
    Matrix m;
    Matrix_construct(&m);
    return Matrix(*Matrix_fromQuaternion(&m, q));
}

static inline Translation Translate(v4sf offset)
{
    Translation m;
    Matrix_construct(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, offset, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    v2di zero = (v2di)(s128)0;
    v2di z = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di y = __builtin_mips5900_pcpyud(z, zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    m.w = w;
    m.x = (v2di)x;
    m.y = y;
    m.z = (v2di)__builtin_mips5900_prot3w(x);
    return Translation(m);
}

template <class A, class B>
static inline Matrix operator*(const A &a, const B &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

/* matching device: one max.s or min.s that the scheduler issues on its own, after the register saves. */
static inline f32 Max(f32 a, f32 b)
{
    f32 r;
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

v4sf BarPart_moveTo(Swing *self, f32 value, f32 angle)
{
    f32 t = Min(Max(value, 0.0f), 1.0f);
    self->value = t;
    v4sf far = Mul(self->to, t);
    s128 pivot = Q(Add(Mul(F(self->from), 1.0f - t), far));

    /* matching device: a copy taken past an empty asm raises the priority of the angle, so that it gets $f21. */
    f32 turned = angle;
    asm("" : "+f"(angle));
    f32 c = fastCos(turned) * 2.0f;
    f32 s = fastSin(turned) * 2.0f;
    v4si arm = Vec4(c, s, 0.0f, 1.0f);

    /* The packed form is converted after the direction is known, which keeps the axis in a vector register. */
    v4si packedAxis = Vec4(0.0f, 0.0f, 1.0f, 1.0f);
    v4sf direction = Normalized(Sub(self->to, F(self->from)));
    v4sf axis = (v4sf)packedAxis;
    v4sf position = Add(F(pivot), Transform(Rotation(Arc(axis, direction)), (v4sf)arm));
    self->current = position;

    Matrix facing = Rotation(ArcCall(axis, Normalized(Sub(F(pivot), position))));
    self->matrix = Translate(self->current) * facing;
    return self->current;
}
