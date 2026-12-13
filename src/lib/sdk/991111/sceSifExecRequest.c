#include "common.h"

typedef void *(*RpcFunction)(int, void *, int);
typedef struct {
    int sid;
    RpcFunction func;
    void *buffer;
    int size;
    RpcFunction callback;
    void *callbackBuffer;
    int callbackSize;
    void *client, *packet;
    int number;
    void *receive;
    int receiveSize, mode;
    u32 rid;
} RpcServer;

typedef struct {
    u8 header[16];
    u32 recordId;
    void *packet;
    u32 rpcId;
    void *client;
    u32 cid;
} RpcReply;

typedef struct {
    void *src, *dst;
    int size, attr;
} SifTransfer;

extern u8 rpcData[] __asm__("D_0076BF40");
int DIntr(void);
int enableInterrupts(void) __asm__("func_0043FBF0");
void sceSifWriteBackDCache(void *, int);
RpcReply *_sceRpcGetFPacket2(void *, int);
RpcReply *getReplyPacket(void *) __asm__("func_00439330");
int sendCommand(u32, void *, int, void *, void *, int) __asm__("func_00438E28");
int submitDma(volatile SifTransfer *, int) __asm__("func_00435EA0");

void sceSifExecRequest(RpcServer *server)
{
    volatile SifTransfer transfers[2];
    RpcReply *reply;
    void *result;
    int length = 0, count, id;

    result = server->func(server->number, server->buffer, server->size);
    if (result)
        length = server->receiveSize;
    if (server->size > 0)
        sceSifWriteBackDCache(server->buffer, server->size);
    if (length > 0)
        sceSifWriteBackDCache(result, length);

    DIntr();
    if (server->rid & 4)
        reply = _sceRpcGetFPacket2(rpcData, server->rid >> 16);
    else
        reply = getReplyPacket(rpcData);
    enableInterrupts();

    reply->client = server->client;
    reply->cid = 0x8000000a;
    if (server->mode) {
        while (!sendCommand(0x80000008, reply, 64, result, server->receive, length)) {
            /* Retry until the reply command has a DMA slot. */
        }
        return;
    }

    reply->rpcId = 0;
    reply->recordId = 0;
    count = 0;
    if (length > 0) {
        transfers[0].src = result;
        transfers[0].dst = server->receive;
        transfers[0].size = length;
        transfers[0].attr = 0;
        ++count;
    }
    transfers[count].src = reply;
    transfers[count].dst = server->packet;
    transfers[count].size = 64;
    transfers[count].attr = 0;
    ++count;
    do {
        id = submitDma(transfers, count);
        if (!id) {
            int i = 0x100000;
            do {
                /* SDK delay before retrying a full DMA queue. */
            } while (--i != -1);
        }
    } while (!id);
}
