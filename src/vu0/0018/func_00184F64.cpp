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
struct Triangle { Point points[3]; Vec center; };
struct Matrix { s128 row[4]; };

/* Builds a basis from the first edge and the direction from its middle to the third point. */
extern "C" void func_00184F64(const Triangle *t, Matrix *m)
{
    Vec second = t->points[1].position;
    Vec first = t->points[0].position;
    Vec side = Normalized(Sub(second, first));
    s128 sideBits = (s128)side;
    Vec middle = Scale(Add(first, second), 0.5f);
    Vec toward = Normalized(Sub(t->points[2].position, middle));
    Vec normal = Normalized(Cross(side, toward));
    Vec up = Cross(normal, side);
    s128 x = SetW(sideBits, 0.0f);
    s128 y = SetW((s128)normal, 0.0f);
    s128 z = SetW((s128)up, 0.0f);
    s128 w = SetW((s128)t->center, 1.0f);
    m->row[0] = x;
    m->row[1] = y;
    m->row[2] = z;
    m->row[3] = w;
}
