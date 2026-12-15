#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* lane x as float (sll x,x,0) and the game square-root helper (mtc1; nop; nop; sqrt.s) */
static inline f32 LengthX(v4sf v)
{
    f32 x, r;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

typedef struct { u8 pad[0x30]; v4sf q30; } T;
T *func_0032D214(v4sf);

f32 func_001084EC(v4sf v) {
    T *t = func_0032D214(v);
    f32 r = 0.0f;
    if (t != NULL) {
        v4sf d;
        d = __builtin_mips5900_vsub(15, v, t->q30, d);
        d = __builtin_mips5900_vmul(15, d, d, d);
        d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
        d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
        r = LengthX(d);
    }
    return r;
}
