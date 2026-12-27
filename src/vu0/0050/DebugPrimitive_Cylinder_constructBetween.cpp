/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: use the VU constant as the last matrix row. */
register Vec unit asm("vf0");

static inline u128 makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: one type for both halves lets equal pairs be shared. */
    u128 xy, zw;
    /* matching device: pack two scalars into the even words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline u128 add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, unit); }
static inline u128 scale(u128 a, f32 b) { return (u128)__builtin_mips5900_vmulf(15, (Vec)a, b, unit); }

/* matching device: the copy constructor keeps by-value arguments in memory. */
struct Vec4 {
    u128 q;
    Vec4(u128 a) { q = a; }
    Vec4(const Vec4 &o) { q = o.q; }
};

struct Matrix;

extern "C" {
extern u8 DebugPrimitive_Cylinder_vtable[]; /* vtable of the tube item */
void Matrix_construct(Matrix *);
void Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32); /* sine */
f32 fastCos(f32); /* cosine */
Matrix *Matrix_makeView(Matrix *, u128 eye, u128 target, u128 up);
Matrix *Matrix_invert(Matrix *, const Matrix *);
f32 i3d_distanceSqPointPoint(const u128 *, const u128 *); /* squared distance */
}

struct Row {
    u128 q;
};
struct Matrix {
    Row r[4];
    Matrix() { Matrix_construct(this); }
};

struct Item {
    void *vtable;
    bool blend, depthOff, translucent;
    Row transform[4];
    u128 color;
    s32 id;
};

static inline f32 getX(Words v)
{
    f32 x;
    /* matching device: the low word of a vector as a float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getW(u128 v)
{
    return getX(__builtin_mips5900_prot3w((Words)__builtin_mips5900_pcpyud((Pair)v, (Pair)(u128)0)));
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Matrix rotX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 r0 = makeVec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = simd_Vector_make(0.0f, c, s, 0.0f),
         r2 = simd_Vector_make(0.0f, -s, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix view(u128 eye, u128 target, u128 up)
{
    Matrix m;
    return Matrix(*Matrix_makeView(&m, eye, target, up));
}

static inline Matrix inverse(const Matrix &a)
{
    Matrix m;
    return Matrix(*Matrix_invert(&m, &a));
}

static inline f32 distance(const Vec4 &a, const Vec4 &b) { return __builtin_sqrtf(i3d_distanceSqPointPoint(&a.q, &b.q)); }

/* Builds a tube item with the given radius that reaches from start to end. */
extern "C" void DebugPrimitive_Cylinder_constructBetween(Item *self, u128 start, u128 end, u128 color, s32 id, f32 radius)
{
    self->vtable = DebugPrimitive_Cylinder_vtable;
    self->depthOff = self->blend = true;
    self->translucent = false;
    Matrix_construct((Matrix *)self->transform);
    self->id = id;
    self->color = color;
    Matrix m = view(scale(add(end, start), 0.5f), end, makeVec4(0.0f, -1.0f, 0.0f, 0.0f));
    Matrix size;
    size.r[0].q = makeVec4(radius, 0.0f, 0.0f, 0.0f);
    size.r[1].q = makeVec4(0.0f, distance(start, end), 0.0f, 0.0f);
    size.r[2].q = makeVec4(0.0f, 0.0f, radius, 0.0f);
    size.r[3].q = (u128)unit;
    m = inverse(m);
    m = m * rotX(1.5707964f) * size;
    *(Matrix *)self->transform = m;
    if (getW(color) != 1.0f) {
        /* matching device: a separate variable, so the value is not shared with the first two flags. */
        bool on = true;
        self->translucent = on;
    }
}
