#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 matrix transform. */
typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Matrix {
    Vec row[4];
    Matrix() {}
    Matrix(const Matrix &m) {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
    }
};

static inline s128 Transform(const Matrix *m, Vec v)
{
    Vec acc = __builtin_mips5900_vmulbc(15, m->row[0], v, 1, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, m->row[1], v, 2, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, m->row[2], v, 4, v);
    return (s128)__builtin_mips5900_vmaddbc(15, acc, m->row[3], v, 8, v);
}

/* matching device: construct the two scalar pairs with EE word packs. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

static inline f32 Low(v4si v)
{
    f32 value;
    /* matching device: extract the low scalar word. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(v));
    return value;
}

/* The comparisons choose a local axis before applying the rotation. */
struct Bounds { u8 pad[0x10]; u128 rotation; v4si extent; };
extern "C" {
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, u128);

/* matching device: return the matrix by value to keep a separate row copy. */
static inline Matrix Rotate(u128 rotation)
{
    Matrix original;
    Matrix_construct(&original);
    return *Matrix_fromQuaternion(&original, rotation);
}

/* Direction across a flat box: the axis along which it is thinnest, turned into the world. */
s128 EntityTransform_getPlaneNormal(Bounds *p)
{
    v4si extent = p->extent;
    f32 x = Low(extent);
    f32 y = Low(__builtin_mips5900_prot3w(extent));
    f32 z = Low((v4si)__builtin_mips5900_pcpyud((v2di)extent, (v2di)(s128)0));
    s128 axis;
    if (x < y && x < z)
        axis = Pack(1.0f, 0.0f, 0.0f, 0.0f);
    else if (y < x && y < z)
        axis = Pack(0.0f, 1.0f, 0.0f, 0.0f);
    else
        axis = Pack(0.0f, 0.0f, 1.0f, 0.0f);

    Matrix m = Rotate(p->rotation);
    return Transform(&m, (Vec)axis);
}
}
