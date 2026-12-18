/* matching device: use VU0 with -fno-regmove to keep the horizontal length calculation ahead of the call. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline f32 GetX(v4sf v)
{
    f32 f;
    /* matching device: read the low word as a float without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 GetY(v4sf v) { return GetX((v4sf)__builtin_mips5900_prot3w((v4si)v)); }

static inline f32 LengthSq(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX(d);
}

extern "C" f32 func_00356894(f32, f32);
extern "C" void func_00331EE4(void *, f32 (*)(f32), f32, f32);
extern "C" f32 func_0057F63C(f32);

extern "C" void func_00355B5C(u8 *self, v4sf v, f32 duration)
{
    /* matching device: insert zero from t7 into the Y lane, keeping X in the low word of t6. */
    register s32 zero asm("t7") = 0;
    register s128 lo asm("t6");
    s128 hi;
    /* matching device: interleave the two low words before restoring Z and W. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(zero), "r"(v));
    hi = (s128)__builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    s128 flat = (s128)__builtin_mips5900_pcpyld((v2di)hi, (v2di)lo);
    f32 xz = __builtin_sqrtf(LengthSq((v4sf)flat));
    func_00331EE4(self + 0x2C, func_0057F63C, func_00356894(xz, GetY(v)), duration);
    /* matching device: keep the return separate from the interpolation call. */
    while (0) {}
}
