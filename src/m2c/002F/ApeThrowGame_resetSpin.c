#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct {
    u8 pad[0x16FC];
    s32 f16FC;
    s32 f1700;
    f32 f1704;
    s32 f1708;
    s32 f170C;
    s32 f1710;
    u8 pad1714[0xC];
    v4si f1720;
    s32 f1730;
    s32 f1734;
} S;

/* Sets everything about spinning the thrown ape to zero before a new throw: speed, power, direction and the count of
 * stick swings. */
void ApeThrowGame_resetSpin(S *p) {
    p->f1704 = 0;
    p->f1720 = Vec4(p->f1704, p->f1704, p->f1704, p->f1704);
    p->f16FC = 0;
    p->f1708 = 0;
    p->f170C = 0;
    p->f1710 = 0;
    p->f1730 = 0;
    p->f1734 = 0;
    p->f1700 = 0;
}
