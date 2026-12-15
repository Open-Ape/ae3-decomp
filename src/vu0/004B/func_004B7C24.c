#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: lane write (pextlw) of the y lane, as src/vu0/0034/func_0034628C.c */
static inline v4si SetY(v4si v, f32 y)
{
    v4si low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4si)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

/* lane x as float (sll x,x,0) and the game square-root helper (mtc1; nop; nop; sqrt.s) */
static inline f32 LengthX(v4sf v)
{
    f32 x, r;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v)); /* matching device: lane x */
    __asm__(".set noreorder\n\tnop\n\tnop\n\tsqrt.s %0,%1\n\t.set reorder" : "=f"(r) : "f"(x)); /* matching device: sqrt helper */
    return r;
}

f32 func_004B7C24(void *a0, void *a1, v4si *v)
{
    v4sf d = (v4sf)SetY(*v, 0.0f);
    v4sf l;
    l = __builtin_mips5900_vmul(15, d, d, l);
    l = __builtin_mips5900_vaddbc(11, l, l, 2, l);
    l = __builtin_mips5900_vaddbc(15, l, l, 4, l);
    return LengthX(l);
}
