/* matching device: -mvu0-use-vf1-vf31 enables vector operations and the VU constant. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: take the reciprocal square root numerator from vf0.w. */
register Vec unit asm("vf0");

/* Replaces the W lane. */
static inline Vec SetW(s128 v, f32 w)
{
    m2c_ee_v4si zw;
    /* matching device: pack the float bits with the Z lane in a general register. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    v = (s128)__builtin_mips5900_pcpyld((m2c_ee_v2di)zw, (m2c_ee_v2di)v);
    return (Vec)v;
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

struct Matrix { Vec row[4]; };

/* Builds a scaled basis from the piece's diagonal and one face, centered on the piece. */
extern "C" void func_00185C38(const Piece *p, Matrix *m)
{
    Vec first = p->points[0].position;
    Vec last = p->points[11].position;
    Vec side = Normalized(Sub(first, last));
    s128 sideBits = (s128)side;
    Vec normal = Normalized(Cross(side, Sub(p->points[1].position, p->points[8].position)));
    Vec center = Add(Scale(Add(first, last), 0.5f), p->center);
    Vec up = Cross(normal, side);
    f32 size = p->size;
    m->row[0] = Scale(SetW((s128)normal, 0.0f), size);
    m->row[1] = Scale(SetW(sideBits, 0.0f), size);
    m->row[2] = Scale(SetW((s128)up, 0.0f), size);
    m->row[3] = SetW((s128)center, 1.0f);
}
