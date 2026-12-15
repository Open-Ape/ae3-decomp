#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: pextlw helper writes y = 0 into the vector */
static inline u128 SetY(u128 v, f32 y)
{
    v4si t;
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "r"((v4si)v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}

/* lane x as float (sll x,x,0) and the game square-root helper (mtc1; nop; nop; sqrt.s) */
static inline f32 LengthX(v4sf v)
{
    f32 x, r;
    /* matching device: lane x move */
    __asm__("sll %0,%1,0" : "=r"(x) : "0"(v));
    /* matching device: .set noreorder keeps the assembler from moving sqrt.s into the jr delay slot */
    __asm__("nop\n\tnop\n\t.set noreorder\n\tsqrt.s %0,%1\n\t.set reorder" : "=f"(r) : "f"(x));
    return r;
}

f32 func_004B7C24(void *self, void *unused, const u128 *v)
{
    v4sf a = (v4sf)SetY(*v, 0.0f);
    v4sf d;
    d = __builtin_mips5900_vmul(15, a, a, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return LengthX(d);
}
