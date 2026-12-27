/*
 * Writes a 6-qword GIF A+D packet setting TEX0_1, TEX1_1, TEX2_1, MIPTBP1_1, MIPTBP2_1 from texture `a` and
 * palette `b` (both: +0 next, +0xC resident flag, +0x10.. register values, +0x24 base block), relocating the CLUT
 * base pointer / CSA by palette index `n` according to the pixel formats (gs_getVramBitsPerPixel: bits per pixel).
 * The packet is accessed through a union qword so its stores alias every load, as in retail.
 */
#include "common.h"

#define FIELD(p, off, T) (*(T *)((u8 *)(p) + (off)))

s32 gs_getVramBitsPerPixel(s32 psm);

typedef union {
    u64 ul64[2];
    u32 ui32[4];
} QWord;


void gsPacket_setTexture(QWord *p, u8 *a, u8 *b, u32 n) {
    s32 cbp = 0;
    s32 csa = 0;
    s32 tbp = 0;
    u64 tex0;
    s32 bpp;
    s32 cbpp;
    s32 psm;
    s32 cpsm;

    p[0].ul64[0] = 0x1000000000008005ULL;
    p[0].ul64[1] = 0xE;
    p[1].ul64[1] = 6;
    p[2].ul64[1] = 0x14;
    p[3].ul64[1] = 0x16;
    p[4].ul64[1] = 0x34;
    p[5].ul64[1] = 0x36;
    if (a == 0) {
        p[1].ul64[0] = 0;
        p[2].ul64[0] = 0;
        p[3].ul64[0] = 0;
        p[4].ul64[0] = 0;
        p[5].ul64[0] = 0;
    } else {
        p[1].ul64[0] = FIELD(a, 0x10, u64);
        p[2].ul64[0] = FIELD(a, 0x18, u64);
        p[3].ul64[0] = FIELD(a, 0x20, u64);
        p[4].ul64[0] = FIELD(a, 0x28, u64);
        p[5].ul64[0] = FIELD(a, 0x30, u64);
        if (FIELD(a, 0xC, s32) == 0) {
            a = FIELD(a, 0x0, u8 *);
            if (a != 0) {
                tbp = FIELD(a, 0x24, s32) << 5;
            }
        }
    }
    if (b != 0) {
        p[1].ul64[0] |= FIELD(b, 0x10, u64);
        p[3].ul64[0] |= FIELD(b, 0x18, u64);
        if (FIELD(b, 0xC, s32) == 0) {
            b = FIELD(b, 0x0, u8 *);
            if (b != 0) {
                cbp = FIELD(b, 0x24, s32) << 5;
            }
        }
        tex0 = p[3].ul64[0];
        psm = (tex0 >> 20) & 0x3F;
        cpsm = (tex0 >> 51) & 0xF;
        bpp = gs_getVramBitsPerPixel(psm);
        cbpp = gs_getVramBitsPerPixel(cpsm);
        if (cbpp == 32 && bpp == 8) {
            cbp += n << 2;
        } else if (cbpp == 32 && bpp == 4) {
            csa = n & 0xF;
            cbp += (n >> 4) << 2;
        } else if (cbpp == 16 && bpp == 8) {
            cbp += n << 1;
        } else if (cbpp == 16 && bpp == 4) {
            csa = n & 0xF;
            cbp += (n >> 4) << 1;
        }
    }
    p[1].ul64[0] += (u64)tbp | ((u64)cbp << 37);
    p[3].ul64[0] += (u64)csa << 56;
    p[4].ul64[0] += (u64)tbp | ((u64)tbp << 20) | ((u64)tbp << 40);
    p[5].ul64[0] += (u64)tbp | ((u64)tbp << 20) | ((u64)tbp << 40);
}
