#include "common.h"

typedef union {
    u64 dw[2];
    u32 w[4];
    u128 quad;
} Qword;

extern const u8 D_007207D0[], D_00720A70[];
void i3dStripBatch_addSetup(u64 *packet, u8 alternate);
void I3dMatrix_copy(void *dst, const void *src);
u32 *i3dStripBatch_packIndices(u32 *out, const u8 *marked, s32 count);

static inline u64 dma_tag(const void *addr, u32 kind, u16 count)
{
    return ((u64)(u32)addr << 32) | kind | count;
}

static inline u64 vif_pair(u32 a, u32 b)
{
    return ((u64)b << 32) | a;
}

/* Fixed slots for the transform, two vertex streams, a mask and marked indices. */
Qword *i3dStripBatch_buildCopiedOneColor(Qword *p, const void *matrix, u32 n, u8 alternate,
                     const u128 *extra, const u128 *color, const u128 *points, const u8 *marked)
{
    s32 i;
    const void *source;
    Qword *stream, *mask, *finish;
    i3dStripBatch_addSetup(p->dw, alternate);
    p[1].dw[0] = 0x10000004;
    p[1].dw[1] = vif_pair(n, 0x6C048006);
    Qword *out = p + 2;
    if (matrix)
        I3dMatrix_copy(out, matrix);

    stream = (Qword *)((u32)p + 0x1B0);
    {
        u16 size = n + 1;
        u32 unpack = (n << 16) | 0x6C0001DC;
        u64 address = (u64)(u32)stream << 32;
        address |= 0x20000000;
        address |= size;
        u64 vif = vif_pair(0, unpack);
        p[6].dw[0] = address;
        p[6].dw[1] = vif;
    }
    if (points) {
        i = n - 1;
        do {
            p[i + 7].quad = points[i];
        } while (--i >= 0);
    }
    if (alternate) {
        mask = (Qword *)((u32)p + 0x300);
        {
            u64 vif = vif_pair(0x14000001, (n << 16) | 0x6C008028);
            u64 address = dma_tag(mask, 0x20000000, n);
            p[27].dw[0] = address;
            stream->dw[1] = vif;
        }
        if (extra) {
            i = n - 1;
            do {
                p[i + 28].quad = extra[i];
            } while (--i >= 0);
        }
    } else {
        mask = (Qword *)((u32)p + 0x300);
        p[27].dw[0] = dma_tag(mask, 0x20000000, 0);
        stream->dw[1] = 0x14000001;
    }
    p[48].dw[0] = 0x10000002;
    mask->dw[1] = vif_pair(0x01000000 | (n << 8), 0x30000000);
    if (color)
        p[49].quad = *color;
    p[50].w[0] = 0x20000000;
    p[50].w[1] = 0x55555555;
    p[50].w[2] = (n << 16) | 0x7C00803C;
    p[50].w[3] = 0x01000101;
    if (!marked) {
        u32 qwc = (n + 7) >> 3;
        {
            u32 unpack = (qwc << 19) | 0x66008050;
            u64 address = dma_tag(D_007207D0, 0x30000000, qwc);
            u64 vif = vif_pair(0, unpack);
            p[51].dw[0] = address;
            p[51].dw[1] = vif;
        }
        finish = (Qword *)((u32)p + 0x390);
        p[52].dw[0] = dma_tag(finish, 0x20000000, 0);
        p[52].dw[1] = 0;
    } else {
        finish = (Qword *)((u32)p + 0x390);
        u32 qwc = (n + 3) >> 2;
        {
            u64 vif = vif_pair(0, (qwc << 18) | 0x65008050);
            u64 address = dma_tag(finish, 0x20000000, qwc);
            p[51].dw[0] = address;
            p[51].dw[1] = vif;
        }
        i3dStripBatch_packIndices(p[52].w, marked, n);
    }
    source = alternate ? D_00720A70 + 0x40 : D_00720A70;
    p[57].dw[0] = dma_tag(source, 0x30000000, 4);
    finish->dw[1] = vif_pair(0x68048000, 0x190);
    p[58].dw[0] = 0x60000000;
    p[58].dw[1] = vif_pair(n, 0x14000001);
    return p;
}
