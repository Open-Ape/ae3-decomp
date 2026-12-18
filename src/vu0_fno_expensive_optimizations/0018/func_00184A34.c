/* matching device: enable VU0 and disable expensive optimizations to keep
 * the vector corrections and scalar loads in their original order. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));

static inline f32 low_float(s128 v)
{
    f32 x;
    /* matching device: transfer the low lane without numeric conversion. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 square_root(f32 x)
{
    /* matching device: keep the root in f0 and preserve the FPU transfer delay. */
    register f32 root asm("$f0");
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(root) : "f"(x));
    return root;
}

static inline s128 add(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, (v4sf)a);
}

static inline s128 sub(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vsub(15, (v4sf)a, (v4sf)b, (v4sf)a);
}

static inline s128 scale(s128 a, f32 factor)
{
    return (s128)__builtin_mips5900_vmulf(15, (v4sf)a, factor, (v4sf)a);
}

static inline f32 distance_xyz(s128 delta)
{
    v4sf d = (v4sf)delta;
    v4sf squares = __builtin_mips5900_vmul(15, d, d, d);
    v4sf xy = __builtin_mips5900_vaddbc(11, squares, squares, 2, squares);
    v4sf xyz = __builtin_mips5900_vaddbc(15, xy, xy, 4, xy);
    return square_root(low_float((s128)xyz));
}

/* The three positions have a 32-byte stride. The lengths are inferred
 * from the pairwise distance tests. */
void func_00184A34(s128 *points)
{
    /* matching device: hold the shared length in f3 and load vf5 first. */
    register f32 side asm("$f3");
    register v4sf second asm("vf5") = M2C_FIELD(points, v4sf *, 0x20);
    /* matching device: retain the load of the first point after the second. */
    s128 a = M2C_FIELD(points, volatile s128 *, 0);
    s128 *cursor = points;
    s128 delta = sub((s128)second, a);
    s128 c = points[4];
    s32 i = 2;
    side = M2C_FIELD(points, f32 *, 0x94);

    /* matching device: keep the error in f1 and the scale factor in f0. */
    register f32 error asm("$f1");
    register f32 factor asm("$f0");
    error = M2C_FIELD(points, f32 *, 0x90) - distance_xyz(delta);
    factor = error * 0.04f;
    s128 offset = scale(delta, factor);
    s128 b = add((s128)second, offset);
    a = sub(a, offset);
    points[2] = b;
    delta = sub(c, a);
    points[0] = a;

    error = side - distance_xyz(delta);
    factor = error * 0.04f;
    offset = scale(delta, factor);
    c = add(c, offset);
    a = sub(a, offset);
    points[4] = c;
    delta = sub(c, b);
    points[0] = a;

    error = side - distance_xyz(delta);
    factor = error * 0.04f;
    offset = scale(delta, factor);
    b = sub(b, offset);
    c = add(c, offset);
    s128 sum = add(a, b);
    points[2] = b;
    points[4] = c;

    s128 center = scale(sum, 0.5f);
    do {
        --i;
        *cursor = sub(*cursor, center);
        cursor += 2;
    } while (i >= 0);

    s128 origin = add(points[6], center);
    /* matching device: replace the W lane with the bit pattern of 1.0f. */
    s128 high = m2c_ee_prot3w(m2c_ee_ppacw_bits(0x3F800000, origin));
    points[6] = m2c_ee_pcpyld(high, origin);
}
