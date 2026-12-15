/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"
#include "m2c_macros.h"
typedef int Vec __attribute__((vector_size(16)));
s32 func_00334700(void *, s32);
static inline Vec pair(f32 lo, f32 hi)
{
    Vec v;
    /* matching device: pack two float words without a stack transfer */
    asm("ppacw %0,%1,%2" : "=r"(v) : "r"(hi), "r"(lo));
    return v;
}

s32 func_0059A6C0(void *self)
{
    void *target = M2C_FIELD(self, void **, 0x20);
    s32 id = M2C_FIELD(self, s32 *, 0x168);
    Vec xy = pair(0.0f, 0.0f);
    /* matching device: keep zw in $15 at initialization */
    register Vec zw asm("$15") = pair(0.0f, 3.0f);
    asm("" : "+r"(zw));
    M2C_FIELD(target, s128 *, 0xD0) = (s128)__builtin_mips5900_ppacw(xy, zw);
    M2C_FIELD(self, s32 *, 0x168) = func_00334700(target, id);
    return 0;
}
