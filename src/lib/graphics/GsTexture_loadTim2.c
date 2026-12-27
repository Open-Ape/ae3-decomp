/* GsTexture_loadTim2 / GsTexture_setupInVram: texture setup from a TIM2 picture / from a texture descriptor.
   Built with x030926 -O2 -G0.
   Retail behaves as if (nearly) every memory access had alias set 0, which is what -fno-strict-aliasing gives.
   This file gets the same result with types alone: union-member accesses get alias set 0 in GCC 3.2, so the
   stack locals w/h/lw/lh are one-member unions (S32U), TexDesc is reached through a union, and the GS register
   words go through GsU; Texture's int fields keep the ":32" bitfield form (struct alias set). */
#include "common.h"

typedef unsigned long u_long __attribute__((mode(DI)));

#define GS_TEX0(tbp, tbw, psm, tw, th, tcc, tfx) \
    ((u_long)((tbp) & 0x3FFF) | ((u_long)((tbw) & 0x3F) << 14) | ((u_long)((psm) & 0x3F) << 20) | \
     ((u_long)((tw) & 0xF) << 26) | ((u_long)((th) & 0xF) << 30) | ((u_long)((tcc) & 1) << 34) | \
     ((u_long)((tfx) & 3) << 35))
#define GS_TEX1(lcm, mxl, mmag, mmin, mtba, l, k) (((u_long)((lcm) & 1)) | ((u_long)((mxl) & 7) << 2) | ((u_long)((mmag) & 1) << 5) | ((u_long)((mmin) & 7) << 6) | ((u_long)((mtba) & 1) << 9) | ((u_long)((l) & 3) << 19) | ((u_long)((k) & 0xFFF) << 32))
#define GS_MIPTBP(tbp1, tbw1, tbp2, tbw2, tbp3, tbw3) \
    ((u_long)((tbp1) & 0x3FFF) | ((u_long)((tbw1) & 0x3F) << 14) | ((u_long)((tbp2) & 0x3FFF) << 20) | \
     ((u_long)((tbw2) & 0x3F) << 34) | ((u_long)((tbp3) & 0x3FFF) << 40) | ((u_long)((tbw3) & 0x3F) << 54))
#define GS_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u_long)((sbp) & 0x3FFF) | ((u_long)((sbw) & 0x3F) << 16) | ((u_long)((spsm) & 0x3F) << 24) | \
     ((u_long)((dbp) & 0x3FFF) << 32) | ((u_long)((dbw) & 0x3F) << 48) | ((u_long)((dpsm) & 0x3F) << 56))
#define GS_TRXREG(rrw, rrh) ((u_long)((rrw) & 0xFFF) | ((u_long)((rrh) & 0xFFF) << 32))

typedef struct {
    u32 totalSize;     /* 0x00 */
    u32 clutSize;      /* 0x04 */
    u32 imageSize;     /* 0x08 */
    u16 headerSize;    /* 0x0C */
    u16 clutColors;    /* 0x0E */
    u8 pictFormat;     /* 0x10 */
    u8 mipMapTextures; /* 0x11 */
    u8 clutType;       /* 0x12 */
    u8 imageType;      /* 0x13 */
    u16 imageWidth;    /* 0x14 */
    u16 imageHeight;   /* 0x16 */
    u_long GsTex0;     /* 0x18 */
    u_long GsTex1;     /* 0x20 */
} Tim2Picture;

typedef union { u_long v; u32 w[2]; } GsU;
typedef union { s32 v; } S32U;

typedef struct {
    u_long bitbltbuf; /* 0x00 */
    u_long trxreg;    /* 0x08 */
    void *data;       /* 0x10 */
    u32 qwc : 32;        /* 0x14 */
    s32 tbp : 32;        /* 0x18 */
    s32 tbw : 32;        /* 0x1C */
} TexLevel;

typedef struct {
    void *buf;         /* 0x000 */
    s32 ready : 32;    /* 0x004 */
    s32 blocks : 32;   /* 0x008 */
    s32 fixed : 32;    /* 0x00C */
    GsU tex0;       /* 0x010 */
    GsU tex1;       /* 0x018 */
    GsU psm;        /* 0x020 */
    GsU miptbp1;    /* 0x028 */
    GsU miptbp2;    /* 0x030 */
    TexLevel lv[7];    /* 0x038 */
    u32 count : 32;    /* 0x118 */
    s32 width;       /* 0x11C */
    s32 height;      /* 0x120 */
} Texture;

typedef struct {
    u32 w : 16;  /* 0x00 */
    u32 h : 16;  /* 0x02 */
    u32 count : 16; /* 0x04 */
    u16 tbp[7];  /* 0x06 */
    u8 psm;      /* 0x14 */
    u8 tcc;      /* 0x15 */
    u8 tfx;      /* 0x16 */
    u8 lcm;      /* 0x17 */
    u8 mmag;     /* 0x18 */
    u8 mmin;     /* 0x19 */
    u8 mtba;     /* 0x1A */
    u8 l;        /* 0x1B */
    u16 k;       /* 0x1C */
} TexDescS;
typedef union { TexDescS s; } TexDesc;

s32 ceilLog2(s32);
s32 gs_getTransferBitsPerPixel(s32);
s32 gs_getBlockAfterPicture(s32, s32, s32, s32);
void GsTexture_releaseVram(Texture *);
Tim2Picture *tim2_getPictureHeader(void *, s32);
s32 tim2_getMipMapSize(Tim2Picture *, s32, s32 *, s32 *);
void *tim2_getImage(Tim2Picture *, s32);

s32 GsTexture_loadTim2(Texture *t, void *tim2, s32 index, u8 alpha) {
    Tim2Picture *ph;
    S32U w;
    S32U h;
    s32 psm;
    u32 i;
    u32 j;
    s32 addr;

    addr = 0;
    GsTexture_releaseVram(t);
    w.v = 0;
    h.v = 0;
    ph = tim2_getPictureHeader(tim2, index);
    tim2_getMipMapSize(ph, 0, &w.v, &h.v);
    t->width = w.v;
    t->height = h.v;
    t->count = ph->mipMapTextures;
    if (ph->imageType == 1) {
        psm = alpha ? 0xA : 2;
    } else if (ph->imageType == 2) {
        psm = 1;
    } else if (ph->imageType == 3) {
        psm = 0;
    } else if (ph->imageType == 4) {
        psm = 0x14;
    } else if (ph->imageType == 5) {
        psm = 0x13;
    } else {
        psm = 0;
    }
    for (i = 0; i < t->count; i++) {
        TexLevel *lv = &t->lv[i];
        S32U lw;
        S32U lh;
        u32 size;
        void *data;

        lw.v = 0;
        lh.v = 0;

        tim2_getMipMapSize(ph, i, &lw.v, &lh.v);
        lv->data = tim2_getImage(ph, i);
        size = lw.v * lh.v;
        size *= gs_getTransferBitsPerPixel(psm);
        lv->tbp = addr;
        lv->qwc = (size + 0x7F) >> 7;
        addr = gs_getBlockAfterPicture(addr, lw.v, lh.v, psm);
        if (psm == 0x13 || psm == 0x14) {
            lv->tbw = ((lw.v + 0x7F) >> 7) << 1;
        } else {
            lv->tbw = (lw.v + 0x3F) >> 6;
        }
        lv->bitbltbuf = GS_BITBLTBUF(lv->tbp, lv->tbw, psm, lv->tbp, lv->tbw, psm);
        lv->trxreg = GS_TRXREG(lw.v, lh.v);
    }
    for (j = t->count; j < 7; j++) {
        t->lv[j].data = 0;
        t->lv[j].qwc = 0;
        t->lv[j].tbp = 0;
        t->lv[j].tbw = 0;
        t->lv[j].bitbltbuf = 0;
        t->lv[j].trxreg = 0;
    }
    t->blocks = (addr + 0x1F) >> 5;
    t->tex0.v = GS_TEX0(t->lv[0].tbp, t->lv[0].tbw, 0, ceilLog2(w.v), ceilLog2(h.v),
                      ph->GsTex0 >> 34, ph->GsTex0 >> 35);
    t->tex1.v = ph->GsTex1;
    t->psm.v = GS_TEX0(0, 0, psm, 0, 0, 0, 0);
    t->miptbp1.v = GS_MIPTBP(t->lv[1].tbp, t->lv[1].tbw, t->lv[2].tbp, t->lv[2].tbw, t->lv[3].tbp, t->lv[3].tbw);
    t->miptbp2.v = GS_MIPTBP(t->lv[4].tbp, t->lv[4].tbw, t->lv[5].tbp, t->lv[5].tbw, t->lv[6].tbp, t->lv[6].tbw);
    t->ready = 1;
    t->fixed = 0;
    return 0;
}

s32 GsTexture_setupInVram(Texture *t, TexDesc *d) {
    u32 i;
    u32 j;

    GsTexture_releaseVram(t);
    t->width = d->s.w;
    t->height = d->s.h;
    t->count = d->s.count;
    for (i = 0; i < t->count; i++) {
        TexLevel *lv = &t->lv[i];
        s32 lw = d->s.w >> i;

        lv->tbp = d->s.tbp[i];
        if (d->s.psm == 0x13 || d->s.psm == 0x14) {
            lv->tbw = ((lw + 0x7F) >> 7) << 1;
        } else {
            lv->tbw = (lw + 0x3F) >> 6;
        }
        lv->data = 0;
        lv->qwc = 0;
        lv->bitbltbuf = 0;
        lv->trxreg = 0;
    }
    for (j = t->count; j < 7; j++) {
        t->lv[j].data = 0;
        t->lv[j].qwc = 0;
        t->lv[j].tbp = 0;
        t->lv[j].tbw = 0;
        t->lv[j].bitbltbuf = 0;
        t->lv[j].trxreg = 0;
    }
    t->blocks = 0;
    t->tex0.v = GS_TEX0(t->lv[0].tbp, t->lv[0].tbw, 0, ceilLog2(d->s.w), ceilLog2(d->s.h), d->s.tcc, d->s.tfx);
    t->tex1.v = GS_TEX1(d->s.lcm, d->s.count, d->s.mmag, d->s.mmin, d->s.mtba, d->s.l, d->s.k);
    t->psm.v = GS_TEX0(0, 0, d->s.psm, 0, 0, 0, 0);
    t->miptbp1.v = GS_MIPTBP(t->lv[1].tbp, t->lv[1].tbw, t->lv[2].tbp, t->lv[2].tbw, t->lv[3].tbp, t->lv[3].tbw);
    t->miptbp2.v = GS_MIPTBP(t->lv[4].tbp, t->lv[4].tbw, t->lv[5].tbp, t->lv[5].tbw, t->lv[6].tbp, t->lv[6].tbw);
    t->ready = 1;
    t->fixed = 1;
    return 0;
}
