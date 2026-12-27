#include "common.h"

typedef struct Node {
    u8 pad0[0x20];
    s32 x20;
    u8 pad24[0x34 - 0x24];
} Node;

typedef struct Ctx {
    u8 pad0[0x4];
    s32 x4;
    u8 pad8[0xC - 0x8];
    s32 xC;
    s32 x10;
    u8 pad14[0x34 - 0x14];
    Node nodes[0x202];      /* 0x34 */
    Node *free[0x200];      /* 0x689C */
    s32 nfree;              /* 0x709C */
    s32 count;              /* 0x70A0 */
    s32 x70A4;
    void *fn;               /* 0x70A8 */
    u8 pad70AC[0x70B0 - 0x70AC];
    f32 x70B0;
    u8 pad70B4[0x70F0 - 0x70B4];
} Ctx;

extern s32 VramBlock_initialize(void *);
extern u64 *dmaPacket_addEnd(u64 *);
extern void *memset(void *, s32, u32);

s32 I3dRender_initialize(Ctx *ctx, s32 a1, s32 a2, s32 a3)
{
    s32 i;
    s32 j;

    memset(ctx, 0, sizeof(Ctx));
    for (i = 0x200; i >= 0; i--) {
        VramBlock_initialize(&ctx->nodes[i]);
        ctx->nodes[i].x20 = 0x100000;
    }
    VramBlock_initialize(&ctx->nodes[0x201]);
    ctx->count = 0x200;
    for (j = 0x1FF; j >= 0; j--) {
        ctx->free[j] = &ctx->nodes[j];
    }
    ctx->xC = a1;
    ctx->x10 = a2;
    ctx->x4 = a3;
    ctx->x70B0 = 0.35f;
    ctx->x70A4 = 0;
    ctx->fn = dmaPacket_addEnd;
    ctx->nfree = 0;
    return 0;
}
