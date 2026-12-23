#include "common.h"

typedef struct SifRpcClient {
    u32 pad0[9];
    void *serve;
    u32 pad28[6];
} SifRpcClient;

extern s32 D_0069A510;
extern s32 D_0069A51C;
extern volatile s32 D_0069A528;
extern s32 D_0069A53C;
extern SifRpcClient D_0069B6D0;
extern char D_00721948[];
extern char D_00721970[];

s32 cmd_sem_init(void);
s32 PollSema(s32 sema);
s32 SignalSema(s32 sema);
void scePrintf(const char *fmt, ...);
s32 sceCdSync(s32 mode);
void sceSifInitRpc(s32 mode);
s32 sceSifBindRpc(SifRpcClient *cd, u32 rpc, s32 mode);

static inline void nopdelay(void)
{
    s32 i = 0x100000;

    do {
    } while (--i != -1);
}

s32 _sceCd_ncmd_prechk(s32 cmd)
{
    cmd_sem_init();
    if (D_0069A528 != PollSema(D_0069A528)) {
        if (D_0069A510 > 0) {
            scePrintf(D_00721948, cmd, D_0069A51C);
        }
        return 0;
    }
    D_0069A51C = cmd;
    if (sceCdSync(1)) {
        SignalSema(D_0069A528);
        return 0;
    }
    sceSifInitRpc(0);
    if (D_0069A53C >= 0) {
        return 1;
    }
    while (1) {
        if (sceSifBindRpc(&D_0069B6D0, 0x80000595, 0) < 0) {
            if (D_0069A510 > 0) {
                scePrintf(D_00721970);
            }
            nopdelay();
            continue;
        }
        if (D_0069B6D0.serve != 0) {
            break;
        }
        nopdelay();
    }
    D_0069A53C = 0;
    return 1;
}
