#include "common.h"

typedef struct {
    u8 b[64];
} Stat64;

typedef struct {
    s32 w[36];
} RpcBuf;

extern Stat64 D_00757D40;
extern Stat64 D_00757DC0;
extern s32 D_00757E00;
extern u8 D_00755940[];
extern RpcBuf D_00755A40;
extern char D_00728138[];

s32 SyncDCache(void *, void *);
s32 DIntr(void);
s32 EIntr(void);
s32 WaitSema(s32);
s32 SignalSema(s32);
s32 DPRINT(const char *, ...);
s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void *, void *);

s32 sceDbcGetDepNumber(s32 arg0)
{
    RpcBuf *buf;
    s32 ret;

    SyncDCache(&D_00757D40, (u8 *)&D_00757D40 + 0x80);
    DIntr();
    D_00757DC0 = D_00757D40;
    EIntr();
    if (((s32 *)&D_00757DC0)[arg0] != 1) {
        return -12;
    }
    WaitSema(D_00757E00);
    buf = &D_00755A40;
    buf->w[0] = arg0;
    if (sceSifCallRpc(D_00755940, 0x80001303, 0, &D_00755A40, 0x90, &D_00755A40, 0x90, 0, 0) < 0) {
        DPRINT(D_00728138);
        SignalSema(D_00757E00);
        return 0;
    }
    ret = buf->w[1];
    SignalSema(D_00757E00);
    return ret;
}
