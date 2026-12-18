#include "common.h"
#include "m2c_macros.h"

typedef long long v2di __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float v4sf __attribute__((vector_size(16)));

void func_00355A50(void *, s128, f32);
u128 func_0047DACC(u128, f32);

/* matching device: interleave the scalar with the vector's low word. */
static inline s128 WithY(s128 v, s32 y)
{
    s128 lo;
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (s128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)lo);
}

/* matching device: -fno-optimize-sibling-calls keeps the final call before the restores. */
void func_0032C900(void *self, f32 t)
{
    u8 *obj = M2C_FIELD(M2C_FIELD(self, void **, 0x64), u8 **, 4);
    f32 height = M2C_FIELD(self, f32 *, 0xBC);
    v4sf pos = (v4sf)WithY(M2C_FIELD(obj, s128 *, 0x20), M2C_FIELD(obj, s32 *, 0x5C));
    v4sf point = (v4sf)func_0047DACC(M2C_FIELD(self, u128 *, 0x80), height);
    /* matching device: subtract into the point register before the transfer to s0. */
    asm("vsub.xyzw %0,%1,%0" : "+j"(point) : "j"(pos));
    /* matching device: reuse s0 for the horizontal difference. */
    register s128 delta asm("s0") = (s128)point;
    asm("" : "+r"(delta));
    v4sf dir = (v4sf)WithY(delta, 0);
    v4sf len = __builtin_mips5900_vmul(15, dir, dir, dir);
    len = __builtin_mips5900_vaddbc(11, len, len, 2, len);
    len = __builtin_mips5900_vaddbc(15, len, len, 4, len);
    /* matching device: use the VU constant register for the reciprocal square root. */
    register v4sf vz asm("vf0");
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, len, 1));
    dir = __builtin_mips5900_vmulf(15, dir, inv, dir);
    func_00355A50((u8 *)self + 0x140, (s128)dir, t);
}
