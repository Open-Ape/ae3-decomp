/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the constant VU0 vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Rows {
    u128 x, y, z, w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Model {
    Rows matrix; /* 0x00 */
    u128 tint;   /* 0x40 */
};

struct Matrix {
    u128 r[4];
    Matrix();
};

struct Owner {
    u8 pad0[0x477];
    u8 lit;          /* 0x477 */
    u8 pad478[0x98];
    u128 matrix[4];  /* 0x510 */
};

struct Self {
    u8 pad0[4];
    Owner *owner;    /* 0x04 */
    u8 pad8[0x34];
    u16 model;       /* 0x3C */
};

extern "C" {
void func_0015DF6C(Model *, const Matrix *);
Model *func_001652A8(u16 *);
void func_00441F40(void *);
void func_00441F70(Matrix *, const void *, const void *);
}

inline Matrix::Matrix() { func_00441F40(this); }

/* matching device: pack the scalar lanes without a memory round trip. */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    v4sf xyz = (v4sf)t;
    v4sf w;
    w = __builtin_mips5900_vmove(7, xyz, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di zero = (v2di)(__int128_t)0;
    v2di last = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 y = (u128)__builtin_mips5900_pcpyud(last, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((v4si)y);
    u128 z = (u128)__builtin_mips5900_prot3w((v4si)x);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = (u128)w;
    return Rows(m);
}

template <class A, class B> static inline Matrix Multiply(const A &a, const B &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

/* Places the attached model relative to its owner and tints it white or black. */
extern "C" void func_00580EB8(Self *self)
{
    Owner *owner = self->owner;
    Matrix m = Multiply(owner->matrix, Translate(MakeVec4(0.0f, 9.5f, -1.0f, 0.0f)));
    func_0015DF6C(func_001652A8(&self->model), &m);
    u128 tint = owner->lit ? MakeVec4(1.0f, 1.0f, 1.0f, 0.0f) : (u128)0;
    func_001652A8(&self->model)->tint = tint;
}
