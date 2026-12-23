#include "common.h"

typedef struct RpcClient {
    /* 0x00 */ void *pkt_addr;
    /* 0x04 */ s32 rpc_id;
    /* 0x08 */ s32 sema;
    /* 0x0C */ u32 mode;
    /* 0x10 */ u32 unk10;
    /* 0x14 */ void *buff;
    /* 0x18 */ void *gp;
    /* 0x1C */ void (*end_function)(void *);
    /* 0x20 */ void *end_param;
    /* 0x24 */ void *server;
} RpcClient;

typedef struct RpcRendPkt {
    /* 0x00 */ u8 hdr[0x1C];
    /* 0x1C */ RpcClient *client;
    /* 0x20 */ u32 cid;
    /* 0x24 */ void *server;
    /* 0x28 */ void *buff;
} RpcRendPkt;

s32 iSignalSema(s32);
s32 _sceRpcFreePacket(void *);

static inline void *set_gp(void *gp) {
    void *old;
    __asm__ volatile("move %0,$gp\n\tmove $gp,%1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

void _request_end(RpcRendPkt *request, void *data) {
    RpcClient *client;

    switch (request->cid) {
    case 0x8000000A:
        client = request->client;
        if (client->end_function != NULL) {
            void *old = set_gp(client->gp);
            client->end_function(client->end_param);
            set_gp(old);
            client = request->client;
        }
        break;
    case 0x80000009:
        client = request->client;
        client->server = request->server;
        client->buff = request->buff;
        break;
    case 0x8000000B:
    default:
        client = request->client;
        break;
    }
    if (client->sema >= 0) {
        iSignalSema(client->sema);
    }
    _sceRpcFreePacket(client->pkt_addr);
    client->pkt_addr = NULL;
}
