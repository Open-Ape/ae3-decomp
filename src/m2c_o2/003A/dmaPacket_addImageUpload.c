#include "common.h"

/* Texture upload packet: DMA cnt tag + GIF A+D tag setting BITBLTBUF, TRXPOS, TRXREG and TRXDIR, then for each
   chunk of at most 0x7FFF quadwords a GIF IMAGE tag and a DMA ref tag to the data. Small uploads copy the
   template at D_006290C0 and patch it. Returns the packet end.
   The &p alias (pq) gives retail's sw a0 at entry and the sw a0 / lw v0 return through the parameter's stack
   slot. In the chunk loop each 64-bit tag word is built in its own u64 variable (image, ref, ref_hi) starting
   from n: that keeps the ORs 64-bit (a plain (u64)n | const is narrowed to a 32-bit OR plus sign extension),
   which is what lets the register allocator reuse one register per tag word like retail. */

typedef struct {
    u64 nloop : 15;
    u64 eop : 1;
    u64 pad16 : 16;
    u64 id : 14;
    u64 pre : 1;
    u64 prim : 11;
    u64 flg : 2;
    u64 nreg : 4;
    u64 regs;
} GifTag;

typedef struct {
    u16 qwc;
    u8 mark;
    u8 id;
    s32 next;
    u32 p[2];
} DmaTag;

typedef struct {
    u64 data;
    u64 addr;
} AD;

typedef struct {
    u128 dma;      /* 0x00 */
    GifTag gif;    /* 0x10 */
    AD bitbltbuf;  /* 0x20 */
    AD trxpos;     /* 0x30 */
    AD trxreg;     /* 0x40 */
    AD trxdir;     /* 0x50 */
    GifTag image;  /* 0x60 */
    DmaTag ref;    /* 0x70 */
} LoadImage;

extern LoadImage D_006290C0;

/* Appends the commands that send a picture to video memory, in parts of at most 0x7FFF quadwords; returns the new end
 * of the packet. */
u128 *dmaPacket_addImageUpload(u128 *p, u64 bitbltbuf, u64 trxpos, u64 trxreg, s32 addr, s32 qwc)
{
    u64 **pq = (u64 **)&p;
    u64 *q;
    s32 n;
    u64 image;
    u64 ref;
    u64 ref_hi;

    if (qwc == 0) {
        return p;
    }
    {
        if (qwc <= 0x7FFF) {
            LoadImage *li = (LoadImage *)p;
            *li = D_006290C0;
            li->bitbltbuf.data = bitbltbuf;
            li->trxpos.data = trxpos;
            li->trxreg.data = trxreg;
            li->image.nloop = qwc;
            li->ref.next = addr;
            li->ref.p[1] = qwc | 0x50000000;
            li->ref.qwc = qwc;
            return (u128 *)(li + 1);
        }
        q = *pq;
        q[0] = 0x10000005;
        q[1] = (u64)0x50000005 << 32;
        q += 2;
        q[0] = 0x1000000000008004ULL;
        q[1] = 0xE;
        q += 2;
        q[0] = bitbltbuf;
        q[1] = 0x50;
        q += 2;
        q[1] = 0x51;
        q[0] = trxpos;
        q += 2;
        q[1] = 0x52;
        q[0] = trxreg;
        q += 2;
        q[1] = 0x53;
        q[0] = 0;
        q += 2;
        do {
            n = qwc;
            if (qwc > 0x7FFF) {
                n = 0x7FFF;
            }
            q[0] = 0x10000001;
            q[1] = (u64)0x50000001 << 32;
            q += 2;
            q[1] = 0;
            image = n;
            image |= 0x8000;
            q[0] = image | ((u64)1 << 59);
            q += 2;
            ref = n;
            ref |= (u64)addr << 32;
            q[0] = ref | 0x30000000;
            ref_hi = n;
            ref_hi |= 0x50000000;
            q[1] = ref_hi << 32;
            addr += n << 4;
            qwc -= n;
            q += 2;
        } while (qwc > 0);
        *pq = q;
    }
    return p;
}
