/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant lanes. */
register Vec unit asm("vf0");

struct Matrix {
    u128 row[4];
    Matrix();
};

struct boss_Missile_006A4358 {
    u8 pad[0xF0];
    u128 point;
    Vec normal;
};

extern "C" {
u128 func_0044BD3C(f32, f32, f32, f32);
u128 func_0044C3C8(Vec, f32);
Matrix *func_00359E74(Matrix *, u128);
Matrix *func_004585E0(Matrix *, u128);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

static inline Vec Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: form the two pairs in integer registers before the final vector pack. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline f32 Dot(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 x;
    /* matching device: extract the low word of the dot product. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Matrix Translation(u128 p)
{
    Matrix m;
    Vec w;
    /* matching device: the XYZ and W moves write every lane before the first use. */
    w = __builtin_mips5900_vmove(7, (Vec)p, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair z = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(z, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, z);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.row[3] = (u128)w;
    m.row[0] = (u128)r0;
    m.row[1] = (u128)r1;
    m.row[2] = (u128)r2;
    return Matrix(m);
}

/* The shortest turn from one unit vector to another. */
static inline u128 Turn(Vec from, Vec to)
{
    f32 k = Dot(from, to) + 1.0f;
    k = __builtin_sqrtf(k + k);
    Vec axis = Cross(from, to);
    axis = __builtin_mips5900_vmulf(15, axis, 1.0f / k, axis);
    return func_0044C3C8(axis, k * 0.5f);
}

static inline Matrix Rotation(u128 q)
{
    Matrix temp;
    return *func_00359E74(&temp, q);
}

static inline Matrix Scaling(f32 k)
{
    Matrix temp;
    return *func_004585E0(&temp, func_0044BD3C(k, k, k, 0.0f));
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    func_00441F70(&result, &a, &b);
    return result;
}

/* Places a double-size unit on the surface, with its Y axis along the normal. */
extern "C" Matrix boss_Missile_006A4358_getWorldMatrix(const boss_Missile_006A4358 *surface)
{
    return Translation(surface->point) * Rotation(Turn(Pack(0.0f, 1.0f, 0.0f, 0.0f), surface->normal))
         * Scaling(2.0f);
}
