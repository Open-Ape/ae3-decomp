#include "common.h"
#include "m2c_macros.h"

typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: use the VU constant register for the reciprocal square root. */
register v4sf vz asm("vf0");
void func_00355A50(void *, s128, f32);

/* matching device: interleave the scalar with the vector's low word. */
static inline s128 WithY(s128 v, s32 y)
{
    s128 lo;
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (s128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)lo);
}

/* matching device: keep the interleaved pair in t6, distinct from the zero input. */
static inline s128 ClearY(s128 v)
{
    register s128 lo asm("t6");
    __asm__("pextlw %0,%1,%2" : "=&r"(lo) : "r"(0), "r"(v));
    return (s128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)lo);
}

s128 func_00355ADC(void *self, s128 point, f32 argf0)
{
    s128 pos = M2C_FIELD(self, s128 *, 0x10);
    v4sf origin = (v4sf)WithY(pos, M2C_FIELD(self, s32 *, 0x4C));
    v4sf delta = __builtin_mips5900_vsub(15, (v4sf)point, origin, (v4sf)point);
    v4sf dir = (v4sf)ClearY((s128)delta);
    v4sf len = __builtin_mips5900_vmul(15, dir, dir, dir);
    len = __builtin_mips5900_vaddbc(11, len, len, 2, len);
    len = __builtin_mips5900_vaddbc(15, len, len, 4, len);
    dir = __builtin_mips5900_vmulf(15, dir, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, len, 1)), dir);
    func_00355A50((u8 *)self + 0xD0, (s128)dir, argf0);
    return (s128)dir;
}
