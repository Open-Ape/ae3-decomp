/* gsImage_addUpload: builds the DMA/VIF packet that draws an object's image list (switch on obj->type: 1/4 upload
 * rectangles through dmaPacket_addImageUpload, 2 calls dmaPacket_addPaletteUpload, 5/6 set up FRAME/SCISSOR/ZBUF/TEST and send 16x16 blocks
 * with their neighbour edges plus an MSCAL per block). Graphics library code: EE GCC 030926 -O2 (build.compiler).
 * The type-tagged union and the QW union make these accesses alias with everything (GCC union type-punning rule),
 * which keeps retail's scheduling of the count loads and the four packet words. */
#include "common.h"
#include "gs.h"

typedef struct {
    u64 pos;
    u64 size;
    s32 data;
    s32 d;
    s32 pad[2];
} Entry;

typedef struct {
    s32 unk0;
    s32 type;
    union {
        struct {
            u8 pad[0x1C];
            s32 a;
            s32 b;
            s32 c;
        } t2;
        struct {
            u8 pad[0x30];
            Entry entries[7];
            u32 count;
        } list;
    } u;
} Obj;

typedef union {
    u64 d[2];
    u32 w[4];
} QW;

typedef struct {
    u8 data[0x100];
    u128 e1[4];
    u128 e2[4];
} Blk;

extern u8 D_0062D330[];
extern u8 D_48[];
extern u8 D_848[];

u64 *dmaPacket_addImageUpload(u64 *p, u64 a, u64 b, u64 c, s32 d, s32 e);
u64 *dmaPacket_addPaletteUpload(u64 *p, u32 a, s32 b, s32 c, s32 d);
/* matching device: the address is a pointer and the last word has 32 bits here; the definition takes both as 64-bit
   values and uses their low halves. */
u64 *dmaPacket_addTag(u64 *p, s32 a, s32 b, void *c, u32 d, s32 e);
u64 *dmaPacket_addGsRegister(u64 *p, u64 reg, u64 data);
u64 *dmaPacket_addVu1Program(u64 *p);

u64 *gsImage_addUpload(Obj *obj, u64 *p, u32 arg2)
{
    switch (obj->type) {
    case 0:
    case 3:
    case 7:
        break;
    case 1: {
        u32 i;
        for (i = 0; i < obj->u.list.count; i++) {
            p = dmaPacket_addImageUpload(p, ((u64)arg2 << 32) + obj->u.list.entries[i].pos, 0, obj->u.list.entries[i].size,
                              obj->u.list.entries[i].data, obj->u.list.entries[i].d);
        }
        break;
    }
    case 4: {
        u32 i;
        for (i = 0; i < obj->u.list.count; i++) {
            Entry *e = &obj->u.list.entries[i];
            s32 w = e->size & 0xFFF;
            s32 h = e->size >> 32;
            s32 j;

            for (j = 0; j < w; j += 16) {
                p = dmaPacket_addImageUpload(p, ((u64)arg2 << 32) + e->pos, (u64)j << 32, ((u64)h << 32) | 0x10,
                                  (s32)((u128 *)e->data + j * h / 4), h * 4);
            }
        }
        break;
    }
    case 2:
        p = dmaPacket_addPaletteUpload(p, arg2, obj->u.t2.a, obj->u.t2.b, obj->u.t2.c);
        break;
    case 5:
    case 6: {
        u32 i;
        p = dmaPacket_addTag(p, 0, 0x50, D_0062D330, 0, 0);
        for (i = 0; i < obj->u.list.count; i++) {
            Entry *e = &obj->u.list.entries[i];
            u64 size = e->size;
            Blk *base = (Blk *)e->data;
            u64 fbp = arg2 >> 5;
            s32 w = size & 0xFFF;
            s32 h = size >> 32;
            s32 wb = w >> 4;
            s32 hb = h >> 4;
            s32 bx, by;

            p = dmaPacket_addGsRegister(p, 0x4D, ((w / 64) << 16) | fbp);
            p = dmaPacket_addGsRegister(p, 0x41, SCE_GS_SET_SCISSOR(0, (u_long)w - 1, 0, (u_long)h - 1));
            p = dmaPacket_addGsRegister(p, 0x19, SCE_GS_SET_XYOFFSET(0, 0));
            p = dmaPacket_addGsRegister(p, 0x4F, SCE_GS_SET_ZBUF(0, 0, 1));
            p = dmaPacket_addGsRegister(p, 0x48, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
            for (bx = 0; bx < wb; bx++) {
                for (by = 0; by < hb; by++) {
                    Blk *blk = &base[bx * hb + by];

                    p = dmaPacket_addTag(p, 0, 0x10, 0, 0x20000000, 0);
                    p = dmaPacket_addTag(p, 1, 0x10, 0, 0, 0x6C018000);
                    ((QW *)p)->w[0] = bx << 8;
                    ((QW *)p)->w[1] = by << 8;
                    ((QW *)p)->w[2] = 0;
                    ((QW *)p)->w[3] = 0;
                    p += 2;
                    p = dmaPacket_addTag(p, 0x10, 0x30, blk, 0, 0x7200C020);

                    p = dmaPacket_addTag(p, 0, 0x10, 0, 0x20000000, 0xF3F3F3F3);
                    p = dmaPacket_addTag(p, 4, 0x30, blk->e1, 0, 0x7240C020);
                    p = dmaPacket_addTag(p, 1, 0x30, by ? &blk[-1].e1[3] : blk->e1, 0, 0x7210C010);
                    p = dmaPacket_addTag(p, 1, 0x30, by == hb - 1 ? &blk->e1[3] : blk[1].e1, 0, 0x7210C060);
                    p = dmaPacket_addTag(p, 4, 0x30, bx == wb - 1 ? blk->e1 : blk[hb].e1, 0,
                                      bx == wb - 1 ? 0x7240C099 : 0x7240C0A0);
                    p = dmaPacket_addTag(p, 1, 0x30,
                                      bx == wb - 1 ? (!by ? blk->e1 : blk[-1].e1) : (!by ? blk[hb].e1 : &blk[hb - 1].e1[3]),
                                      0, bx == wb - 1 ? 0x7210C089 : 0x7210C090);
                    p = dmaPacket_addTag(p, 1, 0x30,
                                      bx == wb - 1 ? (by == hb - 1 ? &blk->e1[3] : blk[1].e1) : (by == hb - 1 ? &blk[hb].e1[3] : blk[hb + 1].e1),
                                      0, bx == wb - 1 ? 0x7210C0D9 : 0x7210C0E0);

                    p = dmaPacket_addTag(p, 0, 0x10, 0, 0x20000000, 0xCFCFCFCF);
                    p = dmaPacket_addTag(p, 4, 0x30, blk->e2, 0, 0x7240C020);
                    p = dmaPacket_addTag(p, 1, 0x30, !by ? blk->e2 : &blk[-1].e2[3], 0, 0x7210C010);
                    p = dmaPacket_addTag(p, 1, 0x30, by == hb - 1 ? &blk->e2[3] : blk[1].e2, 0, 0x7210C060);
                    p = dmaPacket_addTag(p, 4, 0x30, bx == wb - 1 ? blk->e2 : blk[hb].e2, 0,
                                      bx == wb - 1 ? 0x7240C099 : 0x7240C0A0);
                    p = dmaPacket_addTag(p, 1, 0x30,
                                      bx == wb - 1 ? (!by ? blk->e2 : &blk[-1].e2[3]) : (!by ? blk[hb].e2 : &blk[hb - 1].e2[3]),
                                      0, bx == wb - 1 ? 0x7210C089 : 0x7210C090);
                    p = dmaPacket_addTag(p, 1, 0x30,
                                      bx == wb - 1 ? (by == hb - 1 ? &blk->e2[3] : blk[1].e2) : (by == hb - 1 ? &blk[hb].e2[3] : blk[hb + 1].e2),
                                      0, bx == wb - 1 ? 0x7210C0D9 : 0x7210C0E0);

                    p = dmaPacket_addTag(p, 0, 0x10, 0, 0,
                                      ((obj->type == 5 ? (u32)D_848 : (u32)D_48) >> 3) | 0x14000000);
                }
            }
            p = dmaPacket_addGsRegister(p, 0x3F, 0);
        }
        p = dmaPacket_addVu1Program(p);
        break;
    }
    }
    return p;
}
