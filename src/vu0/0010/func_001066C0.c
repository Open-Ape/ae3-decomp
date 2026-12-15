#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

extern f32 D_00635488;

v4sf func_001066C0(v4sf a, v4sf b, f32 t) {
    v4sf d, l;
    d = __builtin_mips5900_vsub(15, b, a, d);
    d = __builtin_mips5900_vmulf(15, d, t, d);
    d = __builtin_mips5900_vmulf(15, d, D_00635488, d);
    d = __builtin_mips5900_vadd(15, d, a, d);
    l = __builtin_mips5900_vmul(15, d, d, l);
    l = __builtin_mips5900_vaddbc(11, l, l, 2, l);
    l = __builtin_mips5900_vaddbc(15, l, l, 4, l);
    return __builtin_mips5900_vmulf(15, d, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, l, 1)), d);
}
