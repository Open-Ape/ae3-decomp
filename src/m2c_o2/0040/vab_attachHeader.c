#include "common.h"

typedef struct {
    s32 pad0[3];
    s32 magic;      /* 0x0C */
    s32 off[6];     /* 0x10 */
    s32 pad28[2];
    s32 ptr[6];     /* 0x30 */
    s32 pad48[13];
    s32 f7C;
} SShd;

typedef struct {
    s32 state;      /* 0x00 */
    s32 hdr;        /* 0x04 */
    s32 pad8[2];
    s32 vol;        /* 0x10 */
    SShd *hdr2;     /* 0x14 */
    s32 n1;         /* 0x18 */
    s32 p1;         /* 0x1C */
    s32 n2;         /* 0x20 */
    s32 p2base;     /* 0x24 */
    s32 p2;         /* 0x28 */
} SndCtx;

/* Checks a sound bank header in memory, converts its table offsets to addresses and fills the bank slot; returns -1 if
 * it is not valid or the slot is taken. */
s32 vab_attachHeader(SndCtx *ctx, SShd *h) {
    if (h->magic != 0x64685353) return -1;
    if (ctx->state == 0) {
        if (h->f7C == -1) ctx->state = 3; else ctx->state = 4;
        ctx->hdr = (s32)h;
        if (h->off[0] != -1) h->ptr[0] = h->off[0] + (s32)h; else h->ptr[0] = 0;
        if (h->off[1] != -1) h->ptr[1] = h->off[1] + (s32)h; else h->ptr[1] = 0;
        if (h->off[2] != -1) h->ptr[2] = h->off[2] + (s32)h; else h->ptr[2] = 0;
        if (h->off[3] != -1) h->ptr[3] = h->off[3] + (s32)h; else h->ptr[3] = 0;
        if (h->off[4] != -1) h->ptr[4] = h->off[4] + (s32)h; else h->ptr[4] = 0;
        if (h->off[5] != -1) h->ptr[5] = h->off[5] + (s32)h; else h->ptr[5] = 0;
        ctx->hdr2 = h;
        if (h->ptr[1] != 0) {
            ctx->n1 = *(u16 *)h->ptr[1];
            ctx->p1 = h->ptr[1] + 2;
        } else {
            ctx->n1 = -1;
            ctx->p1 = 0;
        }
        if (h->ptr[2] != 0) {
            ctx->n2 = *(u16 *)h->ptr[2];
            ctx->p2 = (ctx->p2base = h->ptr[2]) + 2;
        } else {
            ctx->n2 = -1;
            ctx->p2 = 0;
        }
        ctx->vol = 0x7F;
        return 0;
    }
    return -1;
}
