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
    s32 unk0[6];
    s32 rpcId;              /* 0x18 */
    void *receive;          /* 0x1C */
    void *src;              /* 0x20 */
    void *dest;             /* 0x24 */
    s32 size;               /* 0x28 */
} OtherPkt;

typedef struct {
    void *pkt;
    s32 rpcId;
    s32 sema;
} RecvData;

typedef struct {
    s32 unk0[5];
    void *pktAddr;          /* 0x14 */
} PktHdr;

extern u8 _sif_rpc_data[];
extern u8 D_0072B598[];
void *_sceRpcGetPacket(void *);
s32 _sceRpcFreePacket(void *);
s32 CreateSema(SemaParam *);
s32 DeleteSema(s32);
s32 WaitSema(s32);
s32 sceSifSendCmd(u32, void *, s32, s32, s32, s32);

s32 sceSifGetOtherData(RecvData *rd, void *src, void *dest, s32 size, u32 mode)
{
    OtherPkt *pkt;
    SemaParam sp;

    pkt = _sceRpcGetPacket(_sif_rpc_data);
    if (pkt == NULL) {
        return -1;
    }
    rd->pkt = pkt;
    rd->rpcId = pkt->rpcId;
    pkt->src = src;
    pkt->dest = dest;
    pkt->size = size;
    ((PktHdr *)pkt)->pktAddr = pkt;
    pkt->receive = rd;
    if (!(mode & 1)) {
        sp.maxCount = 1;
        sp.initCount = 0;
        sp.option = (u32)D_0072B598;
        rd->sema = CreateSema(&sp);
        if (rd->sema < 0) {
            _sceRpcFreePacket(pkt);
            return -3;
        }
        if (sceSifSendCmd(0x8000000C, pkt, 0x40, 0, 0, 0) == 0) {
            _sceRpcFreePacket(pkt);
            DeleteSema(rd->sema);
            return -2;
        }
        WaitSema(rd->sema);
        DeleteSema(rd->sema);
    } else {
        rd->sema = -1;
        if (sceSifSendCmd(0x8000000C, pkt, 0x40, 0, 0, 0) == 0) {
            _sceRpcFreePacket(pkt);
            return -2;
        }
    }
    return 0;
}
