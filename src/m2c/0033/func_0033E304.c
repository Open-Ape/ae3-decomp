#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline s128 SetY(s128 p, f32 y)
{
    s128 lo;
    /* matching device: replace Y and retain the X lane of p. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    Pair hi = __builtin_mips5900_pcpyud((Pair)p, (Pair)p);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline s128 SetW(s128 p)
{
    Words hi;
    /* matching device: combine Z with the homogeneous coordinate. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(1.0f), "r"(p));
    hi = __builtin_mips5900_prot3w(hi);
    return (s128)__builtin_mips5900_pcpyld((Pair)hi, (Pair)p);
}

s32 func_00343820(void *, s32);
void func_00348C24(void *, s32);
void func_00345520(void *, f32);
s128 func_0047DACC(s128, f32);

void func_0033E304(void *self)
{
    if (func_00343820(self, M2C_FIELD(self, s32 *, 0x84C)) && !M2C_FIELD(self, u8 *, 0x851))
        func_00348C24((u8 *)self + 0x3D0, 3);

    f32 zero = 0.0f;
    M2C_FIELD(self, s32 *, 0x84C) = 0;
    M2C_FIELD(self, s128 *, 0x790) = SetY(M2C_FIELD(self, s128 *, 0x790), zero);
    M2C_FIELD(self, f32 *, 0x24C) = zero;
    M2C_FIELD(self, f32 *, 0x254) = zero;
    M2C_FIELD(self, f32 *, 0x250) = zero;
    M2C_FIELD(self, f32 *, 0x244) = zero;
    M2C_FIELD(self, f32 *, 0x240) = zero;
    func_00345520(self, zero * -78.0f);

    if (M2C_FIELD(self, u8 *, 0x911)) {
        void *p = M2C_FIELD(self, void **, 0x41C);
        /* matching device: load the related object before clearing the flag. */
        asm("" : "+r"(p) :: "memory");
        M2C_FIELD(self, u8 *, 0x911) = 0;
        M2C_FIELD(p, f32 *, 0xE0) = zero;
        M2C_FIELD(p, s32 *, 0xD8) = 0;
    }
    M2C_FIELD(self, u8 *, 0x478) = 0;
    f32 height = M2C_FIELD(self, f32 *, 0x5C);
    M2C_FIELD(self, s128 *, 0x860) = func_0047DACC(M2C_FIELD(self, s128 *, 0x20), height);
    M2C_FIELD(self, s128 *, 0x310) = SetW(SetY(M2C_FIELD(self, s128 *, 0x20), M2C_FIELD(self, f32 *, 0x5C)));
}
