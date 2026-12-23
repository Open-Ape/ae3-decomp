#include "common.h"

typedef struct SifRpcClient {
    u32 pad0[9];
    void *serve;
    u32 pad28[6];
} SifRpcClient;

extern s32 D_0069A510;
extern volatile s32 D_0069A530;
extern s32 D_0069A540;
extern s32 D_0069A550;
extern SifRpcClient D_007461D0;
extern u32 D_00746210;
extern u32 D_0069BF80;
extern char D_00721A68[];
extern char D_00721A30[];
extern char D_00721A50[];

void scePrintf(const char *fmt, ...);
s32 cmd_sem_init(void);
s32 PollSema(s32 sema);
s32 SignalSema(s32 sema);
void sceSifInitRpc(s32 mode);
s32 sceSifBindRpc(SifRpcClient *cd, u32 rpc, s32 mode);
s32 sceSifCallRpc(SifRpcClient *, u32, u32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
s32 DIntr(void);
s32 EIntr(void);
s32 sceCdDiskReady_old(s32 mode);

s32 sceCdDiskReady(s32 mode)
{
    s32 i;
    s32 j;
    s32 result;
    s32 oldei;

    if (D_0069A510 > 0)
        scePrintf(D_00721A68);
    cmd_sem_init();
    if (D_0069A530 != PollSema(D_0069A530))
        return (mode != 8) ? 6 : -1;
    sceSifInitRpc(0);
    i = 0;
    if (D_0069A550 < 0) {
        while (1) {
            if (sceSifBindRpc(&D_007461D0, 0x8000059C, 0) < 0) {
                if (D_0069A510 > 0)
                    scePrintf(D_00721A30);
                j = 0x100000;
                do {
                } while (--j != -1);
                continue;
            }
            if (D_007461D0.serve != 0) {
                D_0069A550 = 0;
                break;
            }
            if (i > 0x10) {
                SignalSema(D_0069A530);
                return sceCdDiskReady_old(mode);
            }
            j = 0x100000;
            do {
            } while (--j != -1);
            i++;
        }
    }
    oldei = DIntr();
    D_0069A540 = 0;
    if (oldei)
        EIntr();
    D_00746210 = mode;
    sceSifWriteBackDCache(&D_00746210, 4);
    if (sceSifCallRpc(&D_007461D0, 0, 0, &D_00746210, 4, &D_0069BF80, 4, 0, 0) < 0) {
        SignalSema(D_0069A530);
        return (mode != 8) ? 6 : -1;
    }
    if (D_0069A510 > 0)
        scePrintf(D_00721A50);
    result = *(u32 *)((u32)&D_0069BF80 | 0x20000000);
    SignalSema(D_0069A530);
    return result;
}
