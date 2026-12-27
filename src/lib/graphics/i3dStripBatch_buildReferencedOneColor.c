/* matching device: x030926 with -O2 -G0 follows the graphics routines. */
#include "common.h"

typedef union {
    u64 dw[2];
    u32 w[4];
    u128 quad;
} Qword;

extern const u8 D_007207D0[], D_00720A70[];
void i3dStripBatch_addSetup(u64 *packet, u8 alternate);

static inline u64 vif_pair(u32 a, u32 b)
{
    return ((u64)b << 32) | a;
}

static inline u64 dma_tag(u32 addr, u32 kind, u16 qwc)
{
    return ((u64)addr << 32) | kind | qwc;
}

/* Write one DMA tag with its two VIF words. */
static inline void emit(Qword *q, u32 addr, u32 kind, u16 qwc, u32 vif0, u32 vif1)
{
    q->dw[0] = dma_tag(addr, kind, qwc);
    q->dw[1] = vif_pair(vif0, vif1);
}

/* As i3dStripBatch_buildReferenced, but with one colour for the whole batch: the VIF row register supplies it through
   a masked unpack, so the packet holds the colour instead of a reference to a colour stream. */
Qword *i3dStripBatch_buildReferencedOneColor(Qword *p, u32 matrix, u32 count, u32 tex, const u128 *color, u32 points, u32 marked)
{
    Qword *tex_tag, *color_tag;

    i3dStripBatch_addSetup(p->dw, tex != 0);
    emit(&p[1], matrix, 0x30000000, 4, count, 0x6C048006);
    emit(&p[2], points, 0x30000000, count, 0, (count << 16) | 0x6C0001DC);
    tex_tag = &p[3];
    if (tex)
        emit(tex_tag, tex, 0x30000000, count, 0x14000001, (count << 16) | 0x6C008028);
    else
        emit(tex_tag, (u32)&p[4], 0x20000000, 0, 0x14000001, 0);
    color_tag = &p[4];
    emit(color_tag, 0, 0x10000000, 2, (count << 8) | 0x01000000, 0x30000000);
    p[5].quad = *color;
    p[6].w[0] = 0x20000000;
    p[6].w[1] = 0x55555555;
    p[6].w[2] = (count << 16) | 0x7C00803C;
    p[6].w[3] = 0x01000101;
    /* Use the default indices or the marked ones. */
    if (!marked) {
        u32 qwc = (count + 7) / 8;
        emit(&p[7], (u32)D_007207D0, 0x30000000, qwc, 0, (qwc << 19) | 0x66008050);
    } else {
        u32 qwc = (count + 3) / 4;
        emit(&p[7], marked, 0x30000000, qwc, 0, (qwc << 18) | 0x65008050);
    }
    emit(&p[8], (u32)(tex ? D_00720A70 + 0x40 : D_00720A70), 0x30000000, 4, 0x68048000, 0x190);
    p[9].dw[0] = 0x60000000;
    p[9].dw[1] = vif_pair(count, 0x14000001);
    return p;
}
