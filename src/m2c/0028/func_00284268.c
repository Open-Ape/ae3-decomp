#include "common.h"

/* Endless worker loop: waits (SleepThread), polls VIF1_MARK (0x10003C30) for a request id with bit 0x4000 set,
 * clears the VIF1 stall (VIF1_FBRST = 8), looks up the request's DMA packet (func_002845DC) and image source
 * object (func_002845F8), optionally reads a GS image back (sceGsSetDefStoreImage / sceGsExecStoreImage on
 * D_0073FB30), then sends the packet on DMA channel 1 and releases the request (func_00284614). */

typedef struct ImageInfo {
    s32 width;
    s32 height;
    s32 size;
    s32 pad;
} ImageInfo;

typedef struct ImageSource ImageSource;
typedef struct ImageSourceVtbl {
    void *slot0;
    void *slot1;
    void *slot2;
    s32 (*getInfo)(ImageSource *self, ImageInfo *info);
} ImageSourceVtbl;
struct ImageSource {
    ImageSourceVtbl *vt;
};

extern s32 D_0073FB30[];

s32 SleepThread(void);
s32 func_002845DC(s32 id);
ImageSource *func_002845F8(s32 id);
u32 *sceDmaGetChan(s32 ch);
s64 func_002845A0(void);
s32 sceGsSetDefStoreImage(void *sp, s16 sbp, s16 sbw, s16 spsm, s16 x, s16 y, s16 w, s16 h);
void FlushCache(s32);
s32 sceDmaSync(u32 *ch, s32, s32);
s32 sceGsExecStoreImage(void *sp, s32 dst);
s32 sceDmaSend(u32 *ch, s32 tag);
s32 func_00284614(s32 id);

void func_00284268(void)
{
    ImageInfo info;
    u32 *ch;
    ImageSource *src;
    s32 id;
    s32 packet;
    u32 stat;

    while (1) {
        SleepThread();
        stat = *(volatile u32 *)0x10003C30;
        *(volatile u32 *)0x10003C30 = 0;
        if (stat & 0x4000) {
            id = stat & 0xFFFF;
            *(volatile u32 *)0x10003C10 = 8;
            packet = func_002845DC(id);
            src = func_002845F8(id);
            if (packet != 0) {
                ch = sceDmaGetChan(1);
                if (src != 0) {
                    src->vt->getInfo(src, &info);
                    if (info.size != 0) {
                        sceGsSetDefStoreImage(D_0073FB30, (u16)(func_002845A0() * 32), info.width / 64, 0, 0, 0,
                                              info.width, info.height);
                        FlushCache(0);
                        sceDmaSync(ch, 0, 0);
                        sceGsExecStoreImage(D_0073FB30, info.size);
                        sceDmaSync(ch, 0, 0);
                    }
                } else {
                    sceDmaSync(ch, 0, 0);
                }
                *ch |= 0x40;
                sceDmaSend(sceDmaGetChan(1), packet);
                func_00284614(id);
            }
        }
    }
}
