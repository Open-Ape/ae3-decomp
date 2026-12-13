#include "common.h"

typedef struct {
    s32 socket, channel, size;
    u8 data[128];
    s32 result;
} DbcTransfer;

typedef struct {
    s32 socket, channel, size;
    u8 data[0x2080];
    s32 result;
} DbcAsyncTransfer;

extern DbcAsyncTransfer largePacket __asm__("D_00755B00");
extern u8 client[] __asm__("D_00755940");
extern u8 asyncClient[] __asm__("D_00755990");
extern s32 sema __asm__("D_00757E00");
extern char sendError[] __asm__("D_007281E0");
extern char lengthError[] __asm__("D_00728270");
extern char busyError[] __asm__("D_007282A0");
s32 func_00435B20(s32);
s32 func_00435B00(s32);
s32 func_00407E90(const char *, ...);
s32 func_00439C28(void *);
typedef void (*RpcCallback)(void *);
s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, RpcCallback, void *);

typedef struct {
    s32 socket, channel, size, receiveSize;
    u8 data[128], output[128];
    s32 result;
} DbcExchange;

extern union { DbcTransfer transfer; DbcExchange exchange; } payload __asm__("D_00755A40");
extern char exchangeError[] __asm__("D_007281C0");

s32 sceDbcSRData(s32 socket, s32 channel, s32 *size, const u8 *data, s32 *receiveSize, u8 *output) __asm__("func_004077A0");
s32 sceDbcSRData(s32 socket, s32 channel, s32 *size, const u8 *data, s32 *receiveSize, u8 *output)
{
    DbcExchange *p;
    int i, result;
    func_00435B20(sema);
    p = &payload.exchange;
    p->socket = socket;
    p->channel = channel;
    p->size = *size;
    p->receiveSize = *receiveSize;
    for (i = 0; i < *size; ++i)
        p->data[i] = data[i];
    if (sceSifCallRpc(client, 0x80001318, 0, &payload.exchange, 0x90, &payload.exchange, 0x90, 0, 0) < 0) {
        func_00407E90(exchangeError);
        func_00435B00(sema);
        return 0;
    }
    if (p->result >= 0) {
        *size = p->size;
        *receiveSize = p->receiveSize;
        for (i = 0; i < p->receiveSize; ++i)
            output[i] = p->output[i];
    }
    result = p->result;
    func_00435B00(sema);
    return result;
}

s32 sceDbcSendData(s32 socket, s32 channel, s32 *size, const u8 *data) __asm__("func_00407930");
s32 sceDbcSendData(s32 socket, s32 channel, s32 *size, const u8 *data)
{
    DbcTransfer *p;
    int i, result;
    func_00435B20(sema);
    p = &payload.transfer;
    p->socket = socket;
    p->channel = channel;
    p->size = *size;
    for (i = 0; i < *size; ++i)
        p->data[i] = data[i];
    if (sceSifCallRpc(client, 0x80001319, 0, &payload.transfer, sizeof(payload.transfer), &payload.transfer, sizeof(payload.transfer), 0, 0) < 0) {
        func_00407E90(sendError);
        func_00435B00(sema);
        return 0;
    }
    if (p->result >= 0)
        *size = p->size;
    result = p->result;
    func_00435B00(sema);
    return result;
}

s32 sceDbcSendData3(s32 socket, s32 channel, s32 *size, const u8 *data, RpcCallback callback) __asm__("func_00407C10");
s32 sceDbcSendData3(s32 socket, s32 channel, s32 *size, const u8 *data, RpcCallback callback)
{
    DbcAsyncTransfer *p;
    int i;
    if (*size > 0x2080) {
        func_00407E90(lengthError, *size);
        return 0;
    }
    func_00435B20(sema);
    if (func_00439C28(asyncClient) == 1) {
        func_00407E90(busyError);
        func_00435B00(sema);
        return 0;
    }
    p = &largePacket;
    p->socket = socket;
    p->channel = channel;
    p->size = *size;
    for (i = 0; i < *size; ++i)
        p->data[i] = data[i];
    if (sceSifCallRpc(asyncClient, 0x8000131c, 1, &largePacket, sizeof(largePacket),
                      &largePacket, sizeof(largePacket), callback, 0) < 0) {
        func_00435B00(sema);
        return 0;
    }
    func_00435B00(sema);
    return 1;
}
