#include "common.h"

typedef struct SifRpcClient {
    u32 pad0[9];
    void *serve;
    u32 pad28[6];
} SifRpcClient;

extern s32 D_0069A510;
extern s32 D_0069A518;
extern volatile s32 D_0069A52C;
extern s32 D_0069A554;
extern SifRpcClient D_0069C080;
extern char D_007219A8[];
extern char D_007219D0[];

s32 cmd_sem_init(void);
s32 PollSema(s32 sema);
s32 SignalSema(s32 sema);
void scePrintf(const char *fmt, ...);
s32 sceCdSyncS(s32 mode);
void sceSifInitRpc(s32 mode);
s32 sceSifBindRpc(SifRpcClient *cd, u32 rpc, s32 mode);

static inline void nopdelay(void)
{
    s32 i = 0x100000;

    do {
    } while (--i != -1);
}

s32 _sceCd_scmd_prechk(s32 cmd)
{
    cmd_sem_init();
    if (D_0069A52C != PollSema(D_0069A52C)) {
        if (D_0069A510 > 0) {
            scePrintf(D_007219A8, cmd, D_0069A518);
        }
        return 0;
    }
    D_0069A518 = cmd;
    if (sceCdSyncS(1)) {
        SignalSema(D_0069A52C);
        return 0;
    }
    sceSifInitRpc(0);
    if (D_0069A554 >= 0) {
        return 1;
    }
    while (1) {
        if (sceSifBindRpc(&D_0069C080, 0x80000593, 0) < 0) {
            if (D_0069A510 > 0) {
                scePrintf(D_007219D0);
            }
            nopdelay();
            continue;
        }
        if (D_0069C080.serve != 0) {
            break;
        }
        nopdelay();
    }
    D_0069A554 = 0;
    return 1;
}
