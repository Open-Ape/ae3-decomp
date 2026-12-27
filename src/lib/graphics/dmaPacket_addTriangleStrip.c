#include "common.h"

/* The packet is a sequence of DMA tags, VIF words and 16-byte vertex attributes. */
typedef union {
    u64 dw[2];
    u32 w[4];
    f32 f[4];
    u128 quad;
} Qword;

extern const u64 D_00720AF0, D_00720AF8;
extern const u128 D_007207B0, D_007207C0;
extern const u8 D_007207D0[], D_00720A70[];
void I3dColor_copy(void *dst, const void *src);
void vu0_copyMatrix(void *dst, const void *src);

static inline u64 vif_pair(u32 a, u32 b)
{
    return ((u64)b << 32) | a;
}

static inline u64 dma_tag(u32 addr, u32 kind, u16 qwc)
{
    return ((u64)addr << 32) | kind | qwc;
}

static inline u32 physical(const void *p)
{
    return ((u32)p << 4) >> 4;
}

Qword *dmaPacket_addTriangleStrip(Qword *p, const void *matrix, u32 count, const u128 *tex,
                     const u128 *constant, const u128 *colors, const u128 *points, const u8 *marked)
{
    u32 tex_addr, color_addr = 0;
    s32 i;

    p->dw[0] = 0x1000000B;
    p->dw[1] = vif_pair(0x01000101, 0x10000000);
    p++;
    p[0].w[0] = 0;
    p[0].w[1] = 0;
    p[0].w[2] = 0;
    p[0].w[3] = 0x6C098000;
    p[1].w[0] = 0x190;
    p[1].w[1] = 0x3F7;
    p[1].w[2] = 0x3F4;
    p[2].dw[0] = tex ? D_00720AF0 : D_00720AF8;
    p[2].dw[1] = 0x512A;
    I3dColor_copy(p + 3, tex ? &D_007207B0 : &D_007207C0);
    p[5].w[0] = 0x190;
    p[5].w[1] = 0x3D6;
    p[5].w[2] = 0x3D2;
    p[5].w[3] = 0;
    p[4].f[0] = p[4].f[1] = p[4].f[2] = p[4].f[3] = 1.0f;
    vu0_copyMatrix(p + 6, matrix);
    p[10].w[0] = 0x60018009;
    p[10].w[1] = 0;
    p[10].w[2] = 0x14000001;
    p[10].w[3] = 0;
    p += 11;
    if (!colors) {
        p->dw[0] = 0x10000004;
        p->dw[1] = vif_pair(0x01005000, 0x30000000);
        p++;
        if (!constant) {
            p->f[0] = p->f[1] = p->f[2] = p->f[3] = 1.0f;
        } else {
            p->quad = *constant;
        }
        p[1].w[0] = 0x20000000;
        p[1].w[1] = 0x55555555;
        p[1].w[2] = 0x7C50003C;
        p[1].w[3] = 0x7C500121;
        p[2].w[0] = 0x01000101;
        p[2].w[1] = 0;
        p[2].w[2] = 0;
        p[2].w[3] = 0x30000000;
        p[3].quad = 0;
        p += 4;
    }

    /* Consecutive batches share the last two points of the strip. */
    do {
        s32 batch = count > 80 ? 80 : count;
        s32 offset;
        Qword *next;
        p->dw[0] = 0x10000000ULL | (u16)(batch + 4);
        p->dw[1] = vif_pair(0x10000000, (batch << 16) | 0x6C0001DC);
        p++;
        for (i = 0; i < batch; i++)
            p[i].quad = points[i];
        p += batch;
        p[0].w[0] = 0;
        p[0].w[1] = 0;
        p[0].w[2] = 0;
        p[0].w[3] = 0x6C028000;
        p[1].w[0] = 0x190;
        p[1].w[1] = 0x3F4;
        p[1].w[2] = 0x3F3;
        p[2].w[0] = 0;
        p[2].w[1] = 0x8000;
        p[2].w[2] = 0;
        p[2].w[3] = batch;
        p[3].w[0] = 0x60028002;
        p[3].w[1] = 0x15;
        p[3].w[2] = 0;
        p[3].w[3] = 0x14000001;
        p += 4;

        /* A DMA NEXT tag skips the copied streams. Later REF tags select each slice. */
        next = p++;
        if (tex) {
            i = batch - 1;
            do {
                p[i].quad = tex[i];
                i--;
                /* matching device: prefetch the preceding cache line on the EE. */
                __asm__ volatile("pref 0,0(%0)" : : "r"((u32)tex + (u32)i * 16 - 64) : "memory");
            } while (i >= 0);
            tex_addr = physical(p);
            p += batch;
        } else {
            tex_addr = 0;
        }
        if (colors) {
            i = batch - 1;
            do {
                /* matching device: bind the offset to t5 to avoid a second loop counter. */
                register u32 off asm("t5") = i * 16;
                *(u128 *)(off + (u32)p) = *(const u128 *)(off + (u32)colors);
                i--;
                /* matching device: prefetch the preceding cache line on the EE. */
                __asm__ volatile("pref 0,0(%0)" : : "r"((u32)colors + (u32)i * 16 - 64) : "memory");
            } while (i >= 0);
            color_addr = physical(p);
            p += batch;
        }
        next->dw[0] = dma_tag(physical(p), 0x20000000, 0);
        next->dw[1] = 0;

        /* matching device: keep the 48-byte index stride in HI1 across draws. */
        register s32 stride asm("hi1") = 48;
        offset = 0;
        do {
            s32 n = batch - offset;
            s32 overlap = 0;
            const u8 *source;
            if (n > 20) {
                n = 20;
                overlap = 2;
            }
            if (tex) {
                u64 vif = vif_pair(0, (n << 16) | 0x6C008028);
                u64 tag = dma_tag(tex_addr + offset * 16, 0x30000000, n);
                p->dw[0] = tag;
                p->dw[1] = vif;
                p++;
            }
            if (colors) {
                u64 vif = vif_pair(0, (n << 16) | 0x6C00803C);
                u64 tag = dma_tag(color_addr + offset * 16, 0x30000000, n);
                p->dw[0] = tag;
                p->dw[1] = vif;
                p++;
            }
            /* Use the default indices or pack four marked indices per quadword. */
            if (!marked) {
                s32 qwc = (n + 7) / 8;
                u64 vif = vif_pair(0, (qwc << 19) | 0x66008050);
                u64 tag = dma_tag((u32)D_007207D0 + (offset / 18) * stride, 0x30000000, qwc);
                p->dw[0] = tag;
                p->dw[1] = vif;
                p++;
            } else {
                s32 qwc = (n + 3) / 4;
                s32 index = offset;
                u64 vif = vif_pair(0, (qwc << 18) | 0x65008050);
                u64 tag = dma_tag(0, 0x10000000, qwc);
                p->dw[0] = tag;
                p->dw[1] = vif;
                p++;
                for (i = 0; i < qwc; i++) {
                    /* matching device: reuse t4 for the offset and output pointer. */
                    register u32 off asm("t4") = i * 16;
                    u32 *out = (u32 *)(off + (u32)p);
                    s32 lane;
                    for (lane = 3; lane >= 0; lane--) {
                        *out = marked[index] ? index + 0x8000 : index;
                        index++;
                        out++;
                    }
                }
                p += qwc;
            }
            source = tex ? D_00720A70 + 0x40 : D_00720A70;
            p->dw[0] = dma_tag((u32)source, 0x30000000, 4);
            p->dw[1] = (u64)0x68048000 | ((u64)0x190 << 32);
            p++;
            p->dw[0] = 0x10000000;
            p->dw[1] = vif_pair(n, 0x14000001);
            p++;
            offset += n - overlap;
        } while (offset != batch);

        batch -= 2;
        count -= batch;
        if (count >= 3) {
            if (tex) tex += batch;
            if (colors) colors += batch;
            if (marked) marked += batch;
            points += batch;
        }
    } while (count >= 3);
    return p;
}
