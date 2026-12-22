/* matching device: -mvu0-use-vf1-vf31 as in the neighbouring files; the unit vector is read from vf0. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 holds the homogeneous unit vector. */
register Vec unit asm("vf0");

static inline f32 GetX(s128 v)
{
    f32 x;
    /* matching device: extract the low word as a float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 GetZ(s128 v) { return GetX(m2c_ee_pcpyud(v, 0)); }
static inline f32 GetW(s128 v) { return GetX(m2c_ee_prot3w(m2c_ee_pcpyud(v, 0))); }

static inline s128 InterleaveLow(f32 a, s128 b)
{
    s128 low;
    /* matching device: insert a float lane from an integer register. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(a), "r"(b));
    return low;
}

static inline s128 SetX(s128 v, f32 x) { return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), m2c_ee_prot3w(InterleaveLow(x, v))); }
static inline s128 SetZ(s128 v, f32 z) { return m2c_ee_pcpyld(m2c_ee_prot3w(InterleaveLow(z, m2c_ee_pcpyud(v, v))), v); }

/* Intersects two upright planes (x * X + z * Z + w = 0) in the XZ plane. Parallel planes give the origin. */
extern "C" s128 func_00185ED8(const s128 *first, const s128 *second)
{
    s128 result = (s128)unit;
    s128 a = *first, b = *second;
    f32 ax = GetX(a), bx = GetX(b);
    f32 az = GetZ(a), bz = GetZ(b);
    f32 aw = -GetW(a), bw = -GetW(b);
    f32 det = az * bx - ax * bz;
    if (det != 0.0f) {
        result = SetX(result, (az * bw - aw * bz) / det);
        result = SetZ(result, (aw * bx - ax * bw) / det);
    }
    return result;
}
