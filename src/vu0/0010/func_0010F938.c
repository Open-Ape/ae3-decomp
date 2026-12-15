#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* lane x as float (sll x,x,0) and the game square-root helper (mtc1; nop; nop; sqrt.s) */
static inline f32 LengthX(v4sf v)
{
    f32 x, r;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    /* matching device: .set noreorder keeps the assembler from moving sqrt.s into the jr delay slot */
    __asm__("nop\n\tnop\n\t.set noreorder\n\tsqrt.s %0,%1\n\t.set reorder" : "=f"(r) : "f"(x));
    return r;
}

register v4sf vz asm("vf0");

typedef struct { u8 pad[0xA0]; v4sf fA0; v4sf fB0; } S;
extern S *D_006302D0;

f32 func_0010F938(void) {
    S *s = D_006302D0;
    v4sf d;
    d = __builtin_mips5900_vsub(15, s->fB0, s->fA0, d);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return LengthX(d);
}
