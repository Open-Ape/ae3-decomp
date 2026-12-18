/* matching device: use VU0 registers and keep scheduling within each basic block. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct Body {
    u8 pad0[0x80];
    v4sf pos;
    u8 pad90[0x2C];
    f32 fBC;
} Body;

typedef struct Obj {
    u8 pad0[4];
    f32 radius;
    Body *body;
} Obj;

extern f32 D_0070C5B4;
u128 func_0047DACC(u128, f32);

static inline f32 length_from_sum(v4sf v)
{
    f32 f;
    /* matching device: read the low lane through a general register. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    /* matching device: retain the square root latency. */
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(f) : "f"(f));
    return f;
}

s32 func_0059193C(Obj *p, u128 a)
{
    v4sf input, d;
    Body *b;
    /* matching device: spill the vector before loading the body, so it survives the call. */
    __asm__("sq %2,%0\n\tlw %1,%3" : "=m"(input), "=r"(b) : "r"(a), "m"(p->body));
    f32 y = b->fBC;
    v4sf r = (v4sf)func_0047DACC((u128)b->pos, y);
    s32 ret = 0;
    /* matching device: hold the difference in vf2 for the following multiply. */
    register v4sf v asm("vf2");
    v = __builtin_mips5900_vsub(15, input, r, r);
    __asm__("" : "+j"(v));
    d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    if (0.0f <= p->radius) {
        d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
        if (length_from_sum(d) <= D_0070C5B4)
            ret = 1;
    }
    return ret;
}
