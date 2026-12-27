#include "common.h"

typedef struct {
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    u32 attr;
    u32 option;
} SemaParam;

typedef struct {
    s32 pad0[5];
    s32 pkt_addr;   /* 0x14 */
    s32 rec_id;     /* 0x18 */
    s32 client;     /* 0x1C */
    u32 sid;        /* 0x20 */
} BindPkt;

typedef struct {
    s32 paddr;      /* 0x00 */
    s32 pid;        /* 0x04 */
    s32 tid;        /* 0x08 */
    s32 mode;       /* 0x0C */
    s32 command;    /* 0x10 */
    s32 pad14[4];
    s32 server;     /* 0x24 */
} ClientData;

extern u8 _sif_rpc_data[];
extern u8 D_0072B5A8[];
BindPkt *_sceRpcGetPacket(void *);
s32 _sceRpcFreePacket(void *);
s32 CreateSema(SemaParam *);
s32 DeleteSema(s32);
s32 WaitSema(s32);
s32 sceSifSendCmd(u32, void *, s32, s32, s32, s32);

s32 sceSifBindRpc(ClientData *bd, u32 request, u32 mode)
{
    SemaParam sema;
    BindPkt *bind;

    bd->command = 0;
    bd->server = 0;
    bind = _sceRpcGetPacket(_sif_rpc_data);
    if (bind == 0)
        return -1;
    bd->pid = bind->rec_id;
    bd->paddr = (s32)bind;
    bind->sid = request;
    bind->pkt_addr = (s32)bind;
    bind->client = (s32)bd;
    if (!(mode & 1)) {
        sema.maxCount = 1;
        sema.initCount = 0;
        sema.option = (u32)D_0072B5A8;
        bd->tid = CreateSema(&sema);
        if (bd->tid < 0) {
            _sceRpcFreePacket(bind);
            return -3;
        }
        if (sceSifSendCmd(0x80000009, bind, 0x40, 0, 0, 0) == 0) {
            _sceRpcFreePacket(bind);
            DeleteSema(bd->tid);
            return -2;
        }
        WaitSema(bd->tid);
        DeleteSema(bd->tid);
    } else {
        bd->tid = -1;
        if (sceSifSendCmd(0x80000009, bind, 0x40, 0, 0, 0) == 0) {
            _sceRpcFreePacket(bind);
            return -2;
        }
    }
    return 0;
}
