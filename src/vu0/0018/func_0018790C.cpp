/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* Catmull-Rom interpolation of four control points. */
extern "C" s128 func_0018790C(const s128 *a, const s128 *b, const s128 *c, const s128 *d, f32 t)
{
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    f32 w0 = t3 * -0.5f + t2 - t * 0.5f;
    f32 w1 = t3 * 1.5f - t2 * 2.5f + 1.0f;
    f32 w2 = t3 * -1.5f + t2 * 2.0f + t * 0.5f;
    f32 w3 = t3 * 0.5f - t2 * 0.5f;

    Vec p0 = __builtin_mips5900_vmulf(15, (Vec)*a, w0, (Vec)*a);
    Vec p1 = __builtin_mips5900_vmulf(15, (Vec)*b, w1, (Vec)*b);
    Vec p2 = __builtin_mips5900_vmulf(15, (Vec)*c, w2, (Vec)*c);
    Vec p3 = __builtin_mips5900_vmulf(15, (Vec)*d, w3, (Vec)*d);
    Vec result = __builtin_mips5900_vadd(15, p0, p1, p0);
    result = __builtin_mips5900_vadd(15, result, p2, result);
    return (s128)__builtin_mips5900_vadd(15, result, p3, result);
}
