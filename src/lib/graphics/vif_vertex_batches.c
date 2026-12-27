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

/* Copy a vertex stream to the packet, last element first. */
static inline void copy(Qword *p, s32 offset, const u128 *src, s32 count)
{
    s32 i = count - 1;
    /* matching device: the shared byte offset keeps one induction variable. */
    do {
        u32 at = i * 16;
        *(u128 *)(at + (u32)p + offset * 16) = *(const u128 *)(at + (u32)src);
    } while (--i >= 0);
}

/* Build one batch of up to 20 vertices with room for its streams in the packet. A stream without
   data keeps its space, and without texture coordinates the chain skips theirs. */
Qword *i3dStripBatch_buildCopied(Qword *p, const void *matrix, u32 count, u8 textured, const u128 *tex,
                     const u128 *colors, const u128 *points, const u8 *marked)
{
    Qword *matrix_data, *tex_tag, *color_tag, *index_tag;

    i3dStripBatch_addSetup(p->dw, textured);
    emit(&p[1], 0, 0x10000000, 4, count, 0x6C048006);
    matrix_data = &p[2];
    if (matrix)
        I3dMatrix_copy(matrix_data, matrix);
    emit(&p[6], (u32)&p[27], 0x20000000, count + 1, 0, (count << 16) | 0x6C0001DC);
    if (points)
        copy(p, 7, points, count);
    tex_tag = &p[27];
    if (textured) {
        emit(tex_tag, (u32)&p[48], 0x20000000, count, 0x14000001, (count << 16) | 0x6C008028);
        if (tex)
            copy(p, 28, tex, count);
    } else {
        emit(&p[27], (u32)&p[48], 0x20000000, 0, 0x14000001, 0);
    }
    color_tag = &p[48];
    emit(color_tag, (u32)&p[69], 0x20000000, count, 0, (count << 16) | 0x6C00803C);
    if (colors)
        copy(p, 49, colors, count);
    /* Use the default indices or pack the marked ones. */
    index_tag = &p[69];
    if (!marked) {
        u32 qwc = (count + 7) / 8;
        emit(index_tag, (u32)D_007207D0, 0x30000000, qwc, 0, (qwc << 19) | 0x66008050);
        emit(&p[70], (u32)&p[75], 0x20000000, 0, 0, 0);
    } else {
        u32 qwc = (count + 3) / 4;
        emit(index_tag, (u32)&p[75], 0x20000000, qwc, 0, (qwc << 18) | 0x65008050);
        i3dStripBatch_packIndices(p[70].w, marked, count);
    }
    emit(&p[75], (u32)(textured ? D_00720A70 + 0x40 : D_00720A70), 0x30000000, 4, 0x68048000, 0x190);
    p[76].dw[0] = 0x60000000;
    p[76].dw[1] = vif_pair(count, 0x14000001);
    return p;
}

/* Reference the vertex streams of one batch in place and end the chain with DMA RET.
   Without texture coordinates the third tag skips to the next one. */
Qword *i3dStripBatch_buildReferenced(Qword *p, u32 matrix, u32 count, u32 tex, u32 colors, u32 points, u32 marked)
{
    Qword *tex_tag, *color_tag, *index_tag;

    i3dStripBatch_addSetup(p->dw, tex != 0);
    emit(&p[1], matrix, 0x30000000, 4, count, 0x6C048006);
    emit(&p[2], points, 0x30000000, count, 0, (count << 16) | 0x6C0001DC);
    tex_tag = &p[3];
    if (tex)
        emit(tex_tag, tex, 0x30000000, count, 0x14000001, (count << 16) | 0x6C008028);
    else
        emit(tex_tag, (u32)&p[4], 0x20000000, 0, 0x14000001, 0);
    color_tag = &p[4];
    emit(color_tag, colors, 0x30000000, count, 0, (count << 16) | 0x6C00803C);
    /* Use the default indices or the marked ones. */
    index_tag = &p[5];
    if (!marked) {
        u32 qwc = (count + 7) / 8;
        emit(index_tag, (u32)D_007207D0, 0x30000000, qwc, 0, (qwc << 19) | 0x66008050);
    } else {
        u32 qwc = (count + 3) / 4;
        emit(index_tag, marked, 0x30000000, qwc, 0, (qwc << 18) | 0x65008050);
    }
    emit(&p[6], (u32)(tex ? D_00720A70 + 0x40 : D_00720A70), 0x30000000, 4, 0x68048000, 0x190);
    p[7].dw[0] = 0x60000000;
    p[7].dw[1] = vif_pair(count, 0x14000001);
    return p;
}
