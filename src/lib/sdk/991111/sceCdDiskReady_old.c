#include "common.h"

typedef struct SifRpcClient {
    u32 pad0[9];
    void *serve;
    u32 pad28[6];
} SifRpcClient;

extern s32 D_0069A510;
extern s32 D_0069A540;
extern volatile s32 D_0069A52C;
extern s32 D_0069A550;
extern SifRpcClient D_007461D0;
extern s32 D_00746210[];
extern s32 D_0069B700[];
extern char D_00721A18[];
extern char D_00721A30[];
extern char D_00721A50[];

void scePrintf(const char *fmt, ...);
s32 DIntr(void);
s32 EIntr(void);
s32 cmd_sem_init(void);
s32 PollSema(s32 sema);
s32 SignalSema(s32 sema);
s32 sceCdSyncS(s32 mode);
void sceSifInitRpc(s32 mode);
s32 sceSifBindRpc(SifRpcClient *cd, u32 rpc, s32 mode);
s32 sceSifWriteBackDCache(void *, s32);
s32 sceSifCallRpc(SifRpcClient *, s32, s32, void *, s32, void *, s32, void *, void *);

static inline void nopdelay(void)
{
    s32 i = 0x100000;

    do {
    } while (--i != -1);
}

s32 sceCdDiskReady_old(s32 mode)
{
    s32 ret;

    if (D_0069A510 > 0) {
        scePrintf(D_00721A18);
    }
    ret = DIntr();
    D_0069A540 = 1;
    if (ret) {
        EIntr();
    }
    cmd_sem_init();
    if (D_0069A52C != PollSema(D_0069A52C)) {
        return 6;
    }
    if (sceCdSyncS(1)) {
        SignalSema(D_0069A52C);
        if (mode == 8) {
            return -1;
        }
        return 6;
    }
    sceSifInitRpc(0);
    if (D_0069A550 < 0) {
        while (1) {
            if (sceSifBindRpc(&D_007461D0, 0x8000059A, 0) < 0) {
                if (D_0069A510 > 0) {
                    scePrintf(D_00721A30);
                }
                nopdelay();
                continue;
            }
            if (D_007461D0.serve != 0) {
                D_0069A550 = 0;
                break;
            }
            nopdelay();
        }
    }
    D_00746210[0] = mode;
    sceSifWriteBackDCache(D_00746210, 4);
    if (sceSifCallRpc(&D_007461D0, 0, 0, D_00746210, 4, D_0069B700, 4, 0, 0) < 0) {
        SignalSema(D_0069A52C);
        if (mode == 8) {
            return -1;
        }
        return 6;
    }
    if (D_0069A510 > 0) {
        scePrintf(D_00721A50);
    }
    ret = *(s32 *)((u32)D_0069B700 | 0x20000000);
    SignalSema(D_0069A52C);
    return ret;
}
