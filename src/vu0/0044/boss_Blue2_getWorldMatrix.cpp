/* matching device: -mvu0-use-vf1-vf31 enables the matrix rows on VU0. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the constant VU0 vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Matrix {
    u128 x, y, z, w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* Inferred from the state test and the three placement vectors. */
struct boss_Blue2 {
    u8 pad[0x58];
    s32 state;
    u8 gap5C[0x94];
    u128 position, facing, scale;
};

extern "C" {
Matrix func_0010647C(u128);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
u128 func_0044BD3C(f32, f32, f32, f32);
}

static inline u128 Splat(f32 x)
{
    v4si pair;
    /* matching device: pair the scalar in a general register before the final pack. */
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(x), "r"(x));
    return (u128)__builtin_mips5900_ppacw(pair, pair);
}

static inline Matrix Translate(u128 t)
{
    Matrix m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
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
    return Matrix(m);
}

static inline Matrix Scale(f32 s)
{
    Matrix m;
    func_00441F40(&m);
    v4sf v = (v4sf)func_0044BD3C(s, s, s, 0.0f);
    m.x = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.y = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.z = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.w = (u128)vz;
    return Matrix(m);
}

static inline Matrix Scale(u128 s)
{
    Matrix m;
    func_00441F40(&m);
    v4sf v = (v4sf)s;
    m.x = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.y = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.z = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.w = (u128)vz;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

/* Placement of the boss model: a plain scale in state 1, otherwise position, facing and both scales. */
extern "C" Matrix boss_Blue2_getWorldMatrix(boss_Blue2 *p)
{
    if (p->state == 1)
        return Translate(Splat(0.0f)) * Scale(2.5f);
    return Translate(p->position) * func_0010647C(p->facing) * Scale(1.8f) * Scale(p->scale);
}
