#include "common.h"

typedef struct { s32 *b; s32 *e; u8 pad[4]; s32 hC; s32 h10; s32 h14; u8 pad2[0xC]; s32 h24; } V;
typedef struct { u8 pad[0x48]; V *v; } S;

void func_0015D7EC(S *p) {
    V *v = p->v;
    s32 n = v->e - v->b;
    s32 m = n * 20;
    if (m < v->h24) {
        v->h24 = m + 3;
        v->hC = n;
    } else {
        v->hC = v->h24 / 20;
        v->h24 = (v->h24 / 20) * 20 + 3;
    }
    v->h14 = 0;
    v->h10 = 0;
}
