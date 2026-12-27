/*
 * Works out Model::matrix from position, rotation and scale, and tells it to the animator. The three angles are
 * turned one after the other: x first, then y, then z.
 *
 * The function is in a file of its own because it does not match in remora_object.cpp yet. The classes: include/game/models/remora_object.h.
 */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef m2c_ee_v2di Pair;
typedef m2c_ee_v4si Words;

/* matching device: vf0 supplies zero in XYZ and one in W. */
register Vec unit asm("vf0");

struct Matrix;
extern "C" {
void Matrix_construct(void *) throw();
Matrix *Matrix_multiply(Matrix *, const void *, const void *) throw();
Matrix *Matrix_fromQuaternion(Matrix *, s128) throw();
f32 fastSin(f32) throw();
f32 fastCos(f32) throw();
s128 simd_Vector_make(f32, f32, f32, f32) throw();
s128 simd_withW(s128, f32) throw();
s128 simd_multiplyQuaternions(s128, s128) throw();
}

/* matching device: copied one row at a time, for the matrix that comes back by pointer. */
struct Quads { s128 row[4]; };

struct Matrix {
    s128 x, y, z, w;
    explicit Matrix(const Quads &m) { *(Quads *)this = m; }
    Matrix() { Matrix_construct(this); }
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* matching device: the basis is copied as doubleword pairs and the translation as floats. */
struct Rows {
    Pair x, y, z;
    Vec w;
    Rows() { Matrix_construct(this); }
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

template <class A>
static inline Matrix operator*(const A &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Rows Translate(s128 t)
{
    Rows m;
    // The two masked moves write all four lanes.
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair z = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(z, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, z);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = (Pair)r0;
    m.y = (Pair)r1;
    m.z = (Pair)r2;
    return Rows(m);
}

static inline Matrix Scale(s128 scale)
{
    Matrix m;
    /* matching device: two empty barriers keep the scale in its integer register and delay the row moves. */
    asm("" : "+r"(scale) : "m"(m));
    asm("" : "+r"(scale));
    Vec s = (Vec)scale;
    m.x = (s128)__builtin_mips5900_vsub(14, s, s, s);
    m.y = (s128)__builtin_mips5900_vsub(13, s, s, s);
    m.z = (s128)__builtin_mips5900_vsub(11, s, s, s);
    m.w = (s128)unit;
    return Matrix(m);
}

static inline f32 GetX(s128 v)
{
    f32 r;
    /* matching device: read the low lane of a packed value as a float. */
    __asm__("sll %0,%1,0" : "=r"(r) : "r"(v));
    return r;
}
static inline f32 GetY(s128 v) { return GetX(m2c_ee_prot3w(v)); }
static inline f32 GetZ(s128 v) { return GetX(m2c_ee_pcpyud(v, 0)); }

static inline s128 SetW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline s128 Times(s128 v, f32 f)
{
    return (s128)__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v);
}

static inline Matrix Rotate(s128 q)
{
    Matrix m;
    return Matrix(*(const Quads *)Matrix_fromQuaternion(&m, q));
}

struct Animator { u8 pad[0x80]; Matrix world; };
struct Model {
    u8 pad[0x50];
    Matrix world;
    s128 position, rotation, scale;
    u8 padC0[0x3C];
    Animator *animator;
};

/* The rotation by an angle about an axis, as a quaternion. */
static inline s128 quaternion(s128 axis, f32 angle)
{
    f32 half = angle * 0.5f;
    s128 v = Times(axis, fastSin(half));
    return simd_withW(v, fastCos(half));
}
/* matching device: the same with the W lane set inline. */
static inline s128 quaternionInline(s128 axis, f32 angle)
{
    f32 half = angle * 0.5f;
    s128 v = Times(axis, fastSin(half));
    return SetW(v, fastCos(half));
}

extern "C" void Model_updateMatrix(Model *self)
{
    self->world = Scale(self->scale);
    s128 r = self->rotation;
    s128 qx = quaternionInline(m2c_ee_vec4_bits(1.0f, 0.0f, 0.0f, 0.0f), GetX(r));
    s128 qy = quaternion(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), GetY(r));
    s128 qz = quaternion(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), GetZ(r));
    s128 q = simd_multiplyQuaternions(simd_multiplyQuaternions(qz, qy), qx);
    self->world = Rotate(q) * self->world;
    self->world = Translate(self->position) * self->world;
    if (self->animator)
        self->animator->world = self->world;
}
