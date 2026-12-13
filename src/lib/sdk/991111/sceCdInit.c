#include "common.h"

typedef struct {
    u32 header[9];
    void *server;
} CdRpcClient;

extern s32 D_0069A510, D_0069A548, D_0069A53C, D_0069A554, D_0069A550;
extern s32 D_0069A538, D_0069A55C, D_0069A558, D_0069A544;
extern volatile s32 D_0069A524, D_0069A54C, D_0069A528, D_0069A52C, D_0069A520;
extern CdRpcClient D_007461A8;
extern s32 D_00746200, D_0069B700[4];
extern const char D_007219E8[], D_00721A08[];

int sceCdSyncS(int);
void sceSifInitRpc(int);
int sceSifBindRpc(CdRpcClient *, u32, int);
int sceSifCallRpc(CdRpcClient *, u32, u32, void *, int, void *, int, void *, void *);
void sceSifWriteBackDCache(void *, int);
int func_004387C8(const char *, ...);
void cdvd_exit(void);
int cmd_sem_init(void);
void PowerOffCB(void);

#define UNCACHED(p) (*(int *)((u32)(p) | 0x20000000))

enum { CD_SERVER_INIT = 0x80000592u };

int sceCdInit(int mode)
{
    int result, version, fsVersion, driverVersion;
    int delay, bound;

    if (sceCdSyncS(1))
        return 0;
    sceSifInitRpc(0);

    D_0069A524 = 1;
    D_0069A54C = -1;
    D_0069A53C = -1;
    D_0069A554 = -1;
    D_0069A550 = -1;
    D_0069A558 = -1;
    D_0069A548 = -1;
    D_0069A538 = 0;
    ++D_0069A55C;

    /* Wait for the IOP CD/DVD initialization service to become available. */
    while (1) {
        bound = sceSifBindRpc(&D_007461A8, CD_SERVER_INIT, 0);
        if (bound < 0) {
            if (D_0069A510 > 0)
                func_004387C8(D_007219E8, bound, D_0069A55C);
            delay = 0x100000;
            do {
            } while (--delay != -1);
            continue;
        }
        if (D_007461A8.server) {
            D_0069A558 = 0;
            break;
        }
        delay = 0x100000;
        do {
        } while (--delay != -1);
    }

    D_00746200 = mode;
    sceSifWriteBackDCache(&D_00746200, 4);
    if (sceSifCallRpc(&D_007461A8, 0, 0, &D_00746200, 4, D_0069B700, 16, 0, 0) < 0) {
        D_0069A524 = 0;
        return 0;
    }

    /* The IOP writes the version reply directly to main memory. */
    fsVersion = UNCACHED(D_0069B700 + 1);
    driverVersion = UNCACHED(D_0069B700 + 2);
    version = UNCACHED(D_0069B700 + 3);
    result = 1;
    if (version != 0xff) {
        if (version == 0xfe)
            D_0069A510 = 1;
        else if (fsVersion / 256 < 2 || driverVersion / 256 < 2)
            result = 2;
    }
    D_0069A524 = 0;

    switch (mode) {
    case 5: /* SCECdEXIT */
        if (D_0069A510 > 0)
            func_004387C8(D_00721A08);
        cdvd_exit();
        D_0069A528 = -1;
        D_0069A52C = -1;
        D_0069A520 = -1;
        D_0069A544 = 0;
        break;
    case 0:
    case 1:
    default:
        cmd_sem_init();
        PowerOffCB();
        *(volatile s32 *)&D_0069A544 = 1;
        break;
    }
    return result;
}
