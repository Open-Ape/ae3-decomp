/* matching device: -fno-schedule-insns preserves the instruction order and register allocation. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

s128 func_0020BC18(void);
s128 func_0020BC24(void);
u128 func_0044BD80(u128, s32, f32);

s128 func_00107080(void)
{
    /* matching device: use vf0 as the constant vector for reciprocal square root. */
    register v4sf vz asm("vf0");
    s128 a = func_0020BC18();
    s128 b = func_0020BC24();
    v4sf d, l;
    /* matching device: retain the temporary lane reference on the stack. */
    struct { v4sf *p; int i; } ref = {&d, 1};
    d = __builtin_mips5900_vsub(15, (v4sf)b, (v4sf)a, d);
    d = (v4sf)func_0044BD80((u128)d, 1, 0.0f);
    l = __builtin_mips5900_vmul(15, d, d, l);
    l = __builtin_mips5900_vaddbc(11, l, l, 2, l);
    l = __builtin_mips5900_vaddbc(15, l, l, 4, l);
    return (s128)__builtin_mips5900_vmulf(15, d, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, l, 1)), d);
}
