#include "common.h"

typedef struct {
    u32 data[9];
    void *serve;
} ClientData;

typedef struct {
    s32 pad;
    s32 used;
    s32 pad2[2];
} FsIob;

extern s32 sceSifInitRpc(s32);
extern s32 DIntr(void);
extern s32 EIntr(void);
extern void *sceSifAddCmdHandler(u32, void *, void *);
extern s32 sceSifBindRpc(ClientData *, u32, s32);
extern s32 _sceFsIobSemaMK(void);
extern s32 WaitSema(s32);
extern s32 SignalSema(s32);
extern s32 sceFsSifCallRpc(ClientData *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
extern void _sceFs_Rcv_Intr(void);
extern void _sceFs_Poff_Intr(void);

extern ClientData D_0076D6C0;
typedef struct {
    s32 a;
    void *b;
} Poff;
extern Poff D_0076D740;
extern u8 D_0076D700[];
extern FsIob D_0076D4C0[32];
extern s32 D_006A1828;
extern void *D_0076BF80[2];
extern u8 D_0076CC40[];
extern u8 D_0076CC00[];
extern u8 D_0076D6E8[4];
extern s32 D_006A181C;
extern s32 D_006A1820;

s32 sceFsInit(void) {
    Poff *q;
    s32 oldi;
    FsIob *p;
    s32 i;
    u8 buf[4];

    q = &D_0076D740;
    sceSifInitRpc(0);
    q->a = 0;
    q->b = 0;
    oldi = DIntr();
    sceSifAddCmdHandler(0x80000011, _sceFs_Rcv_Intr, D_0076D700);
    sceSifAddCmdHandler(0x80000013, _sceFs_Poff_Intr, q);
    if (oldi) {
        EIntr();
    }
    while (1) {
        if (sceSifBindRpc(&D_0076D6C0, 0x80000001, 0) < 0) {
            return -22;
        }
        if (D_0076D6C0.serve != 0) {
            break;
        }
        i = 0x100000;
        while (--i != -1) {
        }
    }
    _sceFsIobSemaMK();
    WaitSema(D_006A1828);
    for (p = D_0076D4C0; p < D_0076D4C0 + 32; p++) {
        p->used = 0;
    }
    SignalSema(D_006A1828);
    D_0076BF80[0] = D_0076CC40;
    D_0076BF80[1] = D_0076CC40 + 0x440;
    if (sceFsSifCallRpc(&D_0076D6C0, 0xFF, 0, D_0076BF80, 8, D_0076CC00, 8, 0, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    memcpy(D_0076D6E8, (void *)((u32)D_0076CC00 | 0x20000000), 4);
    memcpy(buf, (void *)((u32)(D_0076CC00 + 4) | 0x20000000), 4);
    D_006A1820 = *(s32 *)buf == 2;
    D_006A181C = 1;
    return 0;
}
