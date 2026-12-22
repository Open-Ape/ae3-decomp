/* matching device: -mvu0-use-vf1-vf31 enables vector operations and the VU constant. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: take the reciprocal square root numerator from vf0.w. */
register Vec unit asm("vf0");

/* Replaces the W lane. */
static inline s128 SetW(s128 v, f32 w)
{
    m2c_ee_v4si zw;
    /* matching device: pack the float bits with the Z lane in a general register. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"((m2c_ee_v4si)v));
    zw = __builtin_mips5900_prot3w(zw);
    m2c_ee_v2di result = __builtin_mips5900_pcpyld((m2c_ee_v2di)zw, (m2c_ee_v2di)v);
    return (s128)result;
}

/* matching device: reuse the packed variable for the result to fix the register order. */
static inline s128 SetWReused(s128 v, f32 w)
{
    m2c_ee_v4si zw;
    /* matching device: pack the float bits with the Z lane in a general register. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    zw = (m2c_ee_v4si)__builtin_mips5900_pcpyld((m2c_ee_v2di)zw, (m2c_ee_v2di)v);
    return (s128)zw;
}

static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec Scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }

static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec Normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

struct Point { Vec position, delta; };

/* Twelve corner points around a center. */
struct Piece {
    Point points[12];
    Vec center, previous;
    u8 pad1A0[0x10];
    f32 size;
    u8 pad1B4[0xC];
    const Vec *corner[3];
};

struct Matrix { s128 row[4]; };

/* Builds the orientation from three reference corners and centers it on the piece. */
extern "C" void func_00185B5C(const Piece *p, Matrix *m)
{
    Vec origin = *p->corner[0];
    Vec side = Normalized(Sub(origin, *p->corner[1]));
    s128 sideBits = (s128)side;
    Vec normal = Normalized(Cross(side, Sub(origin, *p->corner[2])));
    Vec center = Add(Scale(Add(p->points[0].position, p->points[11].position), 0.5f), p->center);
    Vec up = Cross(normal, side);
    m->row[3] = SetW((s128)center, 1.0f);
    m->row[0] = SetW((s128)up, 0.0f);
    m->row[1] = SetWReused((s128)normal, 0.0f);
    m->row[2] = SetW(sideBits, 0.0f);
}
