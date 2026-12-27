/* matching device: -fno-strict-aliasing preserves the matrix copy order. */
#include "common.h"

typedef struct { u128 a, b, c, d; } Mat;
extern void *D_00649300;
u64 *dmaPacket_addPlainLineStrip(u64 *, void *, Mat *, int, f32 *, void *, u8 *);

/* Adds a separate line for each two successive points to the packet, in one color; for wire shapes and axes. */
u64 *debugDraw_drawLinePairs(u64 *p, const Mat *matrix, void *pts, int count, f32 *color)
{
    /* matching device: alternate matrix loads and stores. The fourth store
     * is free to move into the loop entry branch delay slot. */
    Mat m;
    const volatile Mat *src = matrix;
    const volatile Mat *pMat;
    int i;
    u8 skip[count];
    *(volatile u128 *)&m.a = src->a;
    *(volatile u128 *)&m.b = src->b;
    *(volatile u128 *)&m.c = src->c;
    /* matching device: form the matrix and skip array addresses together. */
    pMat = &m;
    asm("" : "+r"(pMat));
    asm("" : : "r"(skip), "r"(&m));
    m.d = src->d;
    for (i = 0; i < count; ++i) {
        /* matching device: keep the parity calculation in the loop delay slot. */
        asm("" : "+r"(count));
        skip[i] = (i ^ 1) & 1;
    }

    /* matching device: keep the row copies in order for the outgoing argument. */
    volatile Mat copy;
    *(volatile u128 *)&copy.a = pMat->a;
    copy.b = pMat->b;
    copy.c = pMat->c;
    copy.d = pMat->d;
    return dmaPacket_addPlainLineStrip(p, D_00649300, (Mat *)&copy, count, color, pts, skip);
}
