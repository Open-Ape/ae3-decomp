/* I3dRender_writeTextureUpload: flushes the texture list and appends two GS A+D packets.
 * Emits a DMA cnt tag with a VIF FLUSH word, calls I3dRender_unlockTextures(ctx) and
 * q = I3dRender_writeTextureMoves(ctx, q), then walks ctx->head (linked by next) and, for every used
 * slot, uploads the texture with gsPacket_setTexture when its id indexes ctx->entries or
 * releases it with gsPacket_clearTexture otherwise. It then clears ctx->head and appends two
 * DMA cnt + VIF DIRECT + GIFtag(A+D, NREG 1, EOP) packets: TEXFLUSH (0x3F) = 0 and
 * TEX0_1 (6) = D_00720C70. Returns the end of the packet.
 * The packet pointer lives in the stack slot q. ctx->head and q are both void *, and
 * the head is cleared after q is reloaded, so the store waits for that load; the first
 * packet's words go through the PK union (alias set 0). */
#include "common.h"

typedef struct Entry {
    s32 x0;
    s32 a; /* 0x4 */
    s32 b; /* 0x8 */
    s32 c; /* 0xC */
} Entry;

typedef struct Obj Obj;

typedef struct Ctx {
    u8 pad0[0x1C];
    Entry *entries; /* 0x1C */
    u32 count;      /* 0x20 */
    u8 pad24[0x70A4 - 0x24];
    void *head;     /* 0x70A4 */
} Ctx;

struct Obj {
    u8 pad0[0x10];
    u64 **tex;  /* 0x10 */
    s32 *used;  /* 0x14 */
    u8 pad18[0x1C - 0x18];
    Obj *next;  /* 0x1C */
    u8 pad20[0x24 - 0x20];
    u32 *ids;   /* 0x24 */
    u32 n;      /* 0x28 */
};

extern u64 D_00720C70[];

typedef union PK {
    u64 d;
    u32 w;
} PK;

s32 I3dRender_unlockTextures(Ctx *ctx);
u8 *I3dRender_writeTextureMoves(Ctx *ctx, u8 *p);
void gsPacket_setTexture(u64 *tex, s32 a, s32 b, s32 c);
void gsPacket_clearTexture(u64 *tex);

static inline u64 dmatag(u64 qwc, u64 id)
{
    return qwc | (id << 28);
}

u8 *I3dRender_writeTextureUpload(Ctx *ctx, u8 *p)
{
    void *q;
    void **qq = &q;
    u8 *b;
    u8 *tag;
    u8 *dma1;
    u8 *vif1;
    u8 *gif1;
    u8 *dma2;
    u8 *vif2;
    u8 *gif2;
    u32 nreg;
    Obj *obj;
    u64 dt;

    tag = p;
    p += 8;
    *(u32 *)p = 0x11000000;
    p += 4;
    *(u32 *)p = 0;
    p += 4;
    *(volatile u64 *)tag = dmatag(((u32)(p - tag) - 16) >> 4, 1);
    *(void * volatile *)qq = p;
    I3dRender_unlockTextures(ctx);
    q = I3dRender_writeTextureMoves(ctx, q);

    for (obj = ctx->head; obj != NULL; obj = obj->next) {
        u32 *ids = obj->ids;
        u32 n = obj->n;
        u32 i;

        for (i = 0; i < n; i++) {
            if (obj->used[i] != 0) {
                u32 id = ids[i];
                u64 *tex = obj->tex[i];
                if (id < ctx->count) {
                    Entry *e = &ctx->entries[id];
                    gsPacket_setTexture(tex, e->a, e->b, e->c);
                } else {
                    gsPacket_clearTexture(tex);
                }
            }
        }
    }
    nreg = 1;
    b = *qq;
    ctx->head = NULL;
    dma1 = b;
    b += 8;
    ((PK *)b)->w = 0;
    b += 4;
    vif1 = b;
    b += 4;
    gif1 = b;
    b += 16;
    ((PK *)b)[0].d = 0;
    ((PK *)b)[1].d = 0x3F;
    b += 16;
    ((PK *)gif1)[0].d = (u64)((((u32)(b - gif1) - 16) >> 4) / nreg) | ((u64)nreg << 60) | 0x8000;
    ((PK *)gif1)[1].d = 0xE;
    {
    s32 vs = (s32)(b - vif1) - 4;
    dt = dmatag(((u32)(b - dma1) - 16) >> 4, 1);
    ((PK *)vif1)->w = (vs >> 4) | 0x50000000;
    ((PK *)dma1)->d = dt;
    }

    dma2 = b;
    b += 8;
    *(u32 *)b = 0;
    b += 4;
    vif2 = b;
    b += 4;
    gif2 = b;
    b += 16;
    ((u64 *)b)[0] = D_00720C70[0];
    ((u64 *)b)[1] = 6;
    b += 16;
    ((PK *)gif2)[0].d = (u64)((((u32)(b - gif2) - 16) >> 4) / nreg) | ((u64)nreg << 60) | 0x8000;
    ((PK *)gif2)[1].d = 0xE;
    {
    s32 vs = (s32)(b - vif2) - 4;
    dt = dmatag(((u32)(b - dma2) - 16) >> 4, 1);
    ((PK *)vif2)->w = (vs >> 4) | 0x50000000;
    ((PK *)dma2)->d = dt;
    }
    return b;
}
