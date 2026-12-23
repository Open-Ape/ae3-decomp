#include "common.h"

/* SIF RPC "get other data" request, as received (cid 0x8000000C reply is built from it). */
typedef struct RpcOtherDataReq {
    /* 0x00 */ u8 hdr[0x10];
    /* 0x10 */ u32 rec_id;
    /* 0x14 */ s32 pkt_addr;
    /* 0x18 */ u32 rpc_id;
    /* 0x1C */ s32 receive;
    /* 0x20 */ s32 src;
    /* 0x24 */ s32 dest;
    /* 0x28 */ s32 size;
} RpcOtherDataReq;

typedef struct RpcOtherDataPkt {
    /* 0x00 */ u8 hdr[0x10];
    /* 0x10 */ u32 rec_id;
    /* 0x14 */ s32 pkt_addr;
    /* 0x18 */ u32 rpc_id;
    /* 0x1C */ s32 receive;
    /* 0x20 */ u32 cid;
    /* 0x24 */ s32 src;
    /* 0x28 */ s32 dest;
    /* 0x2C */ s32 size;
} RpcOtherDataPkt;

RpcOtherDataPkt *_sceRpcGetFPacket2(void *, s32);
RpcOtherDataPkt *_sceRpcGetFPacket(void *);
s32 isceSifSendCmd(u32, void *, s32, s32, s32, s32);
s32 iSetTimerAlarm(u64, s32 (*)(), void *);
s32 _alarm_rdata();

void _request_rdata(RpcOtherDataReq *request, void *data) {
    RpcOtherDataPkt *pkt;
    s32 pkt_addr;
    s32 receive;

    if (request->rec_id & 4) {
        pkt = _sceRpcGetFPacket2(data, request->rec_id >> 16);
    } else {
        pkt = _sceRpcGetFPacket(data);
    }
    pkt_addr = request->pkt_addr;
    receive = request->receive;
    pkt->pkt_addr = pkt_addr;
    pkt->receive = receive;
    pkt->cid = 0x8000000C;
    pkt->src = request->src;
    pkt->dest = request->dest;
    pkt->size = request->size;
    if (isceSifSendCmd(0x80000008, pkt, 0x40, request->src, request->dest, request->size) == 0) {
        iSetTimerAlarm(0x800, _alarm_rdata, pkt);
    }
}
