#include "common.h"
typedef union { u8 byte; u16 half; u32 word; } IopValue;
typedef struct { IopValue address; u32 type; IopValue data; u32 pad[5]; } Request;
extern Request request __asm__("D_0076D980");
extern char client[] __asm__("D_0076DB80");
int _lf_bind(void);
int sceSifCallRpc(void *, u32, u32, void *, int, void *, int, void *, void *);

int sceSifGetIopAddr(u32 addr, void *value, u32 type)
{
    if (_lf_bind() < 0)
        return -0x10000;
    if ((u32)type >= 3)
        return -0x10002;
    request.address.word = addr;
    request.type = type;
    if (sceSifCallRpc(client, 3, 0, &request, 32, &request, 32, 0, 0) < 0)
        return -0x10001;
    if (type == 0) {
        *(u8 *)value = request.address.byte;
    } else if (type == 1) {
        *(u16 *)value = request.address.half;
    } else if (type == 2) {
        *(u32 *)value = request.address.word;
    } else {
        return -0x10002;
    }
    return 0;
}

int sceSifSetIopAddr(u32 addr, const void *value, u32 type)
{
    if (_lf_bind() < 0)
        return -0x10000;
    request.address.word = addr;
    request.type = type;
    if (type == 0) {
        request.data.byte = *(const u8 *)value;
    } else if (type == 1) {
        request.data.half = *(const u16 *)value;
    } else if (type == 2) {
        request.data.word = *(const u32 *)value;
    } else {
        return -0x10002;
    }
    if (sceSifCallRpc(client, 2, 0, &request, 32, &request, 16, 0, 0) < 0)
        return -0x10001;
    return 0;
}
