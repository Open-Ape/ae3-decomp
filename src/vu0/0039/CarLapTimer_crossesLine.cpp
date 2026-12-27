#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0.w supplies one for the reciprocal square root. */
register Vec unit asm("vf0");

/* Layout inferred from the four corner loads and the crossing time store. */
struct Gate {
    Vec corner[4];
    u8 pad40[0x1C];
    f32 phase;
};

extern "C" {
/* matching device: the vector is passed and returned as a float vector instead of a quadword. */
Vec simd_withW(Vec, f32);
f32 Vector_dot(Vec, Vec);
s32 CarLapTimer_crossesLine(Gate *, s128, s128);
}

/* matching device: read the low word of a quadword register as a float. */
static inline f32 low(Vec v)
{
    f32 f;
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline Vec sub(Vec a, Vec b)
{
    Vec d;
    d = __builtin_mips5900_vsub(15, a, b, d);
    return d;
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec normalize(Vec v)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline Vec withW(Vec v, f32 w)
{
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), (s128)v);
}

/* Plane through p, a and b. */
static inline Vec plane(Vec p, Vec a, Vec b)
{
    Vec n = normalize(cross(sub(a, p), sub(b, p)));
    return simd_withW(n, -Vector_dot(n, p));
}

/* Signed distance of p from the plane. */
static inline f32 side(Vec plane, Vec p)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, plane, p, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vaddbc(15, d, plane, 8, d);
    return low(d);
}

/* Tests whether the segment from a to b crosses the gate from the front, and stores where. */
s32 CarLapTimer_crossesLine(Gate *gate, s128 a, s128 b)
{
    /* matching device: load the first corner through a1. */
    register s128 raw asm("a1") = *(s128 *)&gate->corner[0];
    Vec p = (Vec)raw;
    Vec n = normalize(cross(sub(gate->corner[2], p), sub(gate->corner[1], p)));
    Vec face = withW(n, -Vector_dot(n, (Vec)raw));
    gate->phase = 0.0f;
    f32 da = side(face, (Vec)a);
    if (da > 0.0f)
        return 0;
    f32 db = side(face, (Vec)b);
    if (db < 0.0f)
        return 0;
    if (side(plane((Vec)b, gate->corner[1], gate->corner[0]), (Vec)a) > 0.0f)
        return 0;
    if (side(plane((Vec)b, gate->corner[3], gate->corner[1]), (Vec)a) > 0.0f)
        return 0;
    if (side(plane((Vec)b, gate->corner[2], gate->corner[3]), (Vec)a) > 0.0f)
        return 0;
    if (side(plane((Vec)b, gate->corner[0], gate->corner[2]), (Vec)a) > 0.0f)
        return 0;
    gate->phase = da / (da - db);
    return 1;
}
