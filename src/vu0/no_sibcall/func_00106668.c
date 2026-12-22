/* matching device: -fno-optimize-sibling-calls for instruction scheduling */
#include "common.h"
#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));

/* matching device: read the low word of a vector as a float */
static inline f32 getX(Vec v)
{
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* matching device: preserve the FPU square-root latency */
static inline f32 root(f32 x)
{
    f32 r;
    __asm__(".set push\n\t.set noreorder\n\tnop\n\tnop\n\tsqrt.s %0,%1\n\t.set pop" : "=f"(r) : "f"(x));
    return r;
}

static inline Vec dot3(Vec a, Vec b)
{
    Vec r;
    r = __builtin_mips5900_vmul(15, a, b, r);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    return __builtin_mips5900_vaddbc(15, r, r, 4, r);
}

extern void **D_00630244;
s32 func_00105C74(void **, s32, f32);

s32 func_00106668(Vec a, Vec b, s32 index)
{
    Vec d;
    d = __builtin_mips5900_vsub(15, a, b, d);
    return func_00105C74(D_00630244, index, root(getX(dot3(d, d))));
}
