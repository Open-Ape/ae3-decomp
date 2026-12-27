#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0.w supplies one for the reciprocal square root. */
register Vec unit asm("vf0");

struct Matrix {
    s128 r[4];
    Matrix() {}
    Matrix(const Matrix &m)
    {
        r[0] = m.r[0];
        r[1] = m.r[1];
        r[2] = m.r[2];
        r[3] = m.r[3];
    }
};

extern "C" {
extern s32 D_00699A04;
extern s32 D_00699A08;
extern s128 D_00745290[], D_00745690[], D_00745A90[];
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, Vec);
Vec simd_withW(Vec, f32);
f32 Vector_dot(Vec, Vec);
s32 GsStateEntry_useTexture(s32, s32);
s32 dmaPacket_addTextureSettings(s32, s32);
s32 dmaPacket_addGsRegister(s32, u64, u64);
s32 dmaPacket_addColoredTriangleStrip(s32, Matrix *, s32, s128 *, s128 *, s128 *, s32);
}

/* matching device: read the low word of a quadword register as a float. */
template <class Quad>
static inline f32 low(Quad v)
{
    f32 f;
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 getX(s128 v) { return low(v); }
static inline f32 getZ(s128 v) { return low(m2c_ee_pcpyud(v, 0)); }

static inline f32 distance(f32 a, f32 b)
{
    f32 d;
    /* matching device: take the absolute value in a separate instruction group. */
    asm("abs.s %0,%1" : "=f"(d) : "f"(a - b));
    return d;
}

static inline bool sameColumn(s128 a, s128 b)
{
    return distance(getX(a), getX(b)) < 0.01f && distance(getZ(a), getZ(b)) < 0.01f;
}

static inline s128 withW(s128 v, f32 w)
{
    /* matching device: interleave the new W with the original Z. */
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline Vec sub(Vec a, Vec b)
{
    Vec d;
    d = __builtin_mips5900_vsub(15, a, b, d);
    return d;
}

static inline Vec products(Vec a, Vec b)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normalized(Vec v)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return d;
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* Rotation taking the unit vector a to the unit vector b. */
static inline Vec between(s128 a, Vec b)
{
    f32 d = low(products((Vec)a, b)) + 1.0f;
    f32 len = __builtin_sqrtf(d + d);
    Vec axis = cross((Vec)a, b);
    return simd_withW(__builtin_mips5900_vmulf(15, axis, 1.0f / len, axis), len * 0.5f);
}

static inline Matrix quatMatrix(Vec q)
{
    Matrix m;
    Matrix_construct(&m);
    return *Matrix_fromQuaternion(&m, q);
}

static inline f32 length(Vec v) { return __builtin_sqrtf(Vector_dot(v, v)); }

#define scaled(row, k, lane) __builtin_mips5900_vmulbc(7, (Vec)(row), k, lane, (Vec)(row))

/* The rows of m scaled by the lanes of s, with the position p. */
static inline void place(Matrix &m, s128 s, s128 p)
{
    Vec k = (Vec)s;
    m.r[0] = (s128)scaled(m.r[0], k, 1);
    m.r[1] = (s128)scaled(m.r[1], k, 2);
    m.r[2] = (s128)scaled(m.r[2], k, 4);
    m.r[3] = p;
}

/* Draws a cylinder between two points, unless one is straight above the other. */
extern "C" void trapRender_drawCylinder(s128 from, s128 to, f32 radius)
{
    if (sameColumn(from, to))
        return;
    from = withW(from, 1.0f);
    to = withW(to, 1.0f);
    s128 axisY = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 1.0f);
    Vec q = between(axisY, normalized(sub((Vec)to, (Vec)from)));
    Matrix m = quatMatrix(q);
    f32 height = length(sub((Vec)from, (Vec)to));
    place(m, m2c_ee_vec4_bits(radius, height, radius, 0.0f), withW(from, 1.0f));
    Matrix world(m);
    D_00699A04 = dmaPacket_addTextureSettings(D_00699A04, GsStateEntry_useTexture(D_00699A08, 0));
    D_00699A04 = dmaPacket_addGsRegister(D_00699A04, 0x42, 0x44);
    D_00699A04 = dmaPacket_addColoredTriangleStrip(D_00699A04, &world, 18, D_00745690, D_00745A90, D_00745290, 0);
}
