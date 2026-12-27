// dmaPacket_addPaletteUpload: GS texture upload packet builder. For psm, splits n pixels into chunks of at most max qwords and
// writes, per chunk, a DMA cnt + VIF DIRECT tag, a GIF A+D tag with BITBLTBUF/TRXPOS/TRXREG/TRXDIR, then a DMA cnt +
// DIRECT GIF IMAGE tag and a DMA ref tag pointing at the source data (addr).
// dmaPacket_addVramCopy (VRAM-to-VRAM copy packet) follows; the &p alias is the one of the matched dmaPacket_addImageUpload.
// Built with 030926 at -O2 -G0 (build.compiler / build.flags): like the GS/DMA packet library, this -O2 module is a
// prebuilt library. Its neighbours 0x3A6DD8-0x3AFF08 (src/m2c_o2/003A) match with both 3.2 builds; dmaPacket_addVramCopy
// only matches with 030926 (040921 puts the VIF DIRECT word's dsll32 in t4 instead of t5).
#include "common.h"

typedef unsigned long u_long;

#define SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u_long)(sbp) | ((u_long)(sbw) << 16) | ((u_long)(spsm) << 24) | ((u_long)(dbp) << 32) | \
     ((u_long)(dbw) << 48) | ((u_long)(dpsm) << 56))
#define SCE_GS_SET_TRXPOS(ssax, ssay, dsax, dsay, dir) \
    ((u_long)(ssax) | ((u_long)(ssay) << 16) | ((u_long)(dsax) << 32) | ((u_long)(dsay) << 48) | ((u_long)(dir) << 59))
#define SCE_GS_SET_TRXREG(rrw, rrh) ((u_long)(rrw) | ((u_long)(rrh) << 32))
#define SCE_GS_SET_TRXDIR(xdr) ((u_long)(xdr))
#define SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((u_long)(nloop) | ((u_long)(eop) << 15) | ((u_long)(pre) << 46) | ((u_long)(prim) << 47) | \
     ((u_long)(flg) << 58) | ((u_long)(nreg) << 60))

s32 gs_getTransferBitsPerPixel(s32 psm);
s32 gs_getVramBitsPerPixel(s32 psm);

u_long *dmaPacket_addPaletteUpload(u_long *p, s32 dbp, s32 n, s32 psm, s32 addr)
{
    u_long *volatile r = p;
    s32 bpp = gs_getTransferBitsPerPixel(psm);
    s32 step = ((gs_getVramBitsPerPixel(psm) << 8) + 0x7FF) >> 11;
    s32 qwc = (n * bpp + 0x7F) >> 7;
    s32 max = (bpp << 8) >> 7;
    u_long *q = r;
    s32 bp = dbp;

    while (qwc > 0) {
        s32 c = qwc;
        s32 h = 16;
        s32 w = 16;
        if (qwc >= max) {
            c = max;
        } else if (n == 16 && (u32)psm < 2) {
            w = 8;
            h = 2;
        } else {
            h = (qwc << 7) / (bpp * 16);
        }
        q[0] = 0x10000005;
        q[1] = (u_long)0x50000005 << 32;
        q += 2;
        q[0] = SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1);
        q[1] = 0xE;
        q += 2;
        q[0] = SCE_GS_SET_BITBLTBUF(0, 0, 0, bp, 1, psm);
        q[1] = 0x50;
        q += 2;
        q[0] = SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0);
        q[1] = 0x51;
        q += 2;
        q[0] = SCE_GS_SET_TRXREG(w, h);
        q[1] = 0x52;
        q += 2;
        q[0] = SCE_GS_SET_TRXDIR(0);
        q[1] = 0x53;
        q += 2;
        q[0] = 0x10000001;
        q[1] = (u_long)0x50000001 << 32;
        q += 2;
        q[0] = SCE_GIF_SET_TAG(c, 1, 0, 0, 2, 0);
        q[1] = 0;
        q += 2;
        q[0] = ((u_long)addr << 32) | (u_long)c | 0x30000000;
        q[1] = (u_long)(c | 0x50000000) << 32;
        q += 2;
        qwc -= c;
        addr += c * 16;
        bp += step;
    }
    r = q;
    return r;
}


u_long *dmaPacket_addVramCopy(u_long *p, u32 src, u32 dst, s32 n)
{
    u_long **pq = (u_long **)&p;
    u_long *q;
    s32 off;
    s32 inc;

    if (n == 0) {
        return p;
    }
    if (src == dst) {
        return p;
    }
    q = *pq;
    q[0] = (u_long)(u32)((n * 4 + 1) | 0x10000000);
    q[1] = (u_long)((n * 4 + 1) | 0x50000000) << 32;
    q += 2;
    q[0] = (u_long)(u32)(n | 0x8000) | ((u_long)4 << 60);
    q[1] = 0xEEEE;
    q += 2;
    if (dst < src) {
        off = 0;
        inc = 32;
    } else {
        off = n * 32 - 32;
        inc = -32;
    }
    do {
        q[0] = (u_long)(u32)((src + off) | 0x10000) | ((u_long)(dst + off) << 32) | ((u_long)1 << 48);
        q[1] = 0x50;
        q += 2;
        q[0] = 0;
        q[1] = 0x51;
        q += 2;
        q[0] = ((u_long)32 << 32) | 64;
        q[1] = 0x52;
        q += 2;
        q[0] = 2;
        q[1] = 0x53;
        q += 2;
        off += inc;
    } while (--n != 0);
    *pq = q;
    return p;
}
