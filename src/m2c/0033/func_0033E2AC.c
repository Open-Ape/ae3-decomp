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

typedef struct {
    u8 pad0[0x20]; v4si q20;
    u8 pad1[0x5C - 0x30]; f32 f5C;
    u8 pad2[0xE0 - 0x60]; v4si qE0;
    u8 pad3[0x844 - 0xF0]; s32 f844;
    u8 pad4[0x84C - 0x848]; s32 f84C;
    u8 pad5[0x860 - 0x850]; v4si q860; v4si q870; v4si q880;
    u8 pad6[0x911 - 0x890]; u8 b911;
} S;

void func_0033E2AC(S *p, s32 mode) {
    p->f84C = mode;
    p->f844 = 0;
    if (p->b911 == 0) {
        p->b911 = mode == 13;
        p->q860 = SetY(p->q20, p->f5C);
        p->q870 = p->qE0;
    }
    p->q880 = SetY(p->q20, p->f5C);
}
