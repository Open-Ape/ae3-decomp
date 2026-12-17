#include "common.h"

typedef struct Blk { u128 v[4]; } Blk;

typedef struct S {
    u8 pad0[0x10];
    u128 pts[4];
    Blk blk[3];
    u128 edges[3];
    void *src;
    s32 pad144;
    s32 unk148;
} S;

void func_00186480(S *s, void *dst, void *src);
u128 func_00185ED8(u128 *a, u128 *b);
u16 func_0021B3F8(void *src);
s32 func_0021B404(void *src, s32 i);

/* matching device: -mno-check-zero-division preserves the modulo instruction sequence. */
void func_001865F8(S *s) {
    s32 i;
    Blk *b;

    func_00186480(s, s->pts, s->src);
    i = 0;
    do {
        s32 n = i + 1;
        s->edges[i] = func_00185ED8(&s->pts[i], &s->pts[n % 3]);
        i = n;
    } while (i < 3);
    s32 j = 0;

    b = &s->blk[0];
    for (; j < func_0021B3F8(s->src); j++) {
        func_00186480(s, b, (void *)func_0021B404(s->src, j));
        b++;
    }
    s->unk148 = 0;
}
