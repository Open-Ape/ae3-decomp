#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { f32 x, y, z, pad; f32 f10, f14, f18, f1C; } Src;
typedef struct { v4si v; f32 f10, f14, f18, f1C; } Dst;

s32 func_0027F048(Src *s, Dst *d) {
    v4si xy;
    v4si zw;
    int ok = 1;

    /* matching device: list x before y and limit the pending list to two for the first scalar store. */
    __asm__("ppacw %0,%2,%1" : "=r"(xy) : "r"(s->x), "r"(s->y));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(s->z));
    d->f10 = s->f10;
    d->v = __builtin_mips5900_ppacw(zw,xy);
    d->f14 = s->f14;
    d->f18 = s->f18;
    d->f1C = s->f1C;
    return ok;
}
