#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct { u8 pad[0x20]; v4sf q20; } P;
typedef struct { u8 pad[0x86C]; P **pts; u8 pad2[4]; s32 n; } S;

/* Returns the unnormalized path direction at a node, using only the available segment at either end. */
v4sf SkyGenerator_getPathTangent(S *s, s32 i) {
    s32 prev = i - 1;
    s32 next = i + 1;
    v4sf a, b;
    if (prev < 0) {
        prev = 0;
    }
    if (!(next < s->n)) {
        next = s->n - 1;
    }
    a = __builtin_mips5900_vsub(15, s->pts[i]->q20, s->pts[prev]->q20, a);
    b = __builtin_mips5900_vsub(15, s->pts[next]->q20, s->pts[i]->q20, b);
    return __builtin_mips5900_vadd(15, a, b, a);
}
