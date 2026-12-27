/* matching device: folder uses -fno-delayed-branch for instruction scheduling. */
#include "common.h"
#include "m2c_macros.h"

typedef float v4sf __attribute__((vector_size(16)));

/* matching device: extract the low lane and preserve the square root delay. */
static inline f32 length(v4sf v)
{
    f32 x;
    v = __builtin_mips5900_vmul(15, v, v, v);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(x) : "f"(x));
    return x;
}

s32 monkeyBody_runsFast(void *self)
{
    s32 result = 0;
    if (M2C_FIELD(self, s32 *, 0x40) == 0) {
        v4sf v = M2C_FIELD(self, v4sf *, 0x60);
        f32 threshold = M2C_FIELD(M2C_FIELD(self, void **, 8), f32 *, 0x368) * 0.9f;
        result = 1;
        if (!(threshold < length(v))) result = 0;
    }
    return result;
}
