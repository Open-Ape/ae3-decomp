#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

static inline v4si SetY(v4si v, f32 y)
{
    v4si low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4si)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

static inline f32 LengthX(v4sf v)
{
    f32 x, r;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    /* matching device: .set noreorder keeps the assembler from moving sqrt.s into the jr delay slot */
    __asm__("nop\n\tnop\n\t.set noreorder\n\tsqrt.s %0,%1\n\t.set reorder" : "=f"(r) : "f"(x));
    return r;
}

typedef struct { u8 pad[0x210]; v4si f210; u8 pad2[0x2C]; f32 f24C; } S;

f32 PlayerBody_getFlatSpeed(S *p) {
    v4si v = SetY(p->f210, p->f24C);
    v4sf l;
    v = SetY(v, 0.0f);
    l = __builtin_mips5900_vmul(15, (v4sf)v, (v4sf)v, l);
    l = __builtin_mips5900_vaddbc(11, l, l, 2, l);
    l = __builtin_mips5900_vaddbc(15, l, l, 4, l);
    return LengthX(l);
}
