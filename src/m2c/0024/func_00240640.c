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

typedef struct { u8 pad[0x20]; v4si f20; u8 f30; u8 pad31[0xF]; u128 f40; u128 f50; } S;
extern S *D_006490CC;

void func_00240640(void) {
    S *p = D_006490CC;
    if (p != NULL) {
        p->f30 = 0;
        p->f20 = Vec4(1.0f, 1.0f, 1.0f, 1.0f);
        p->f40 = 0;
        p->f50 = 0;
    }
}
