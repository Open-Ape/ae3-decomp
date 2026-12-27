#include "common.h"

typedef struct {
    s32 socket, result;
    s32 words[34];
} DbcPacket;

extern DbcPacket packet __asm__("D_00755A40");
extern u8 dbcClient[] __asm__("D_00755940");
extern s32 dbcSema __asm__("D_00757E00");
extern s32 dbcInitialized __asm__("D_0069E330");
extern char deleteError[] __asm__("D_00728118");
extern char initError[] __asm__("D_00728158");
extern char resetError[] __asm__("D_00728178");
extern char statusError[] __asm__("D_00728198");

s32 WaitSema(s32);
s32 SignalSema(s32);
s32 DPRINT(const char *, ...);
s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void *, void *);

#define SOCKET_REQUEST(name, command, error, available) \
    s32 name(s32 socket) \
{ \
    s32 result; \
    if (!(available)) return 0; \
    WaitSema(dbcSema); \
    packet.socket = socket; \
    if (sceSifCallRpc(dbcClient, command, 0, &packet, sizeof(packet), &packet, sizeof(packet), 0, 0) < 0) { \
        DPRINT(error); \
        SignalSema(dbcSema); \
        return 0; \
    } \
    result = packet.result; \
    SignalSema(dbcSema); \
    return result; \
}

SOCKET_REQUEST(sceDbcDeleteSocket, 0x80001302, deleteError, dbcInitialized)
SOCKET_REQUEST(sceDbcInitSocket, 0x80001315, initError, 1)
SOCKET_REQUEST(sceDbcResetSocket, 0x80001316, resetError, 1)
SOCKET_REQUEST(sceDbcGetDeviceStatus, 0x80001317, statusError, 1)

s32 dbc_queryPortAndSlot(const s32 *device)
{
    s32 result;
    WaitSema(dbcSema);
    packet.words[0] = 2;
    packet.words[2] = device[2];
    packet.words[3] = device[3];
    if (sceSifCallRpc(dbcClient, 0x8000131d, 0, &packet, sizeof(packet), &packet, sizeof(packet), 0, 0) < 0) {
        DPRINT(statusError);
        SignalSema(dbcSema);
        return -1;
    }
    result = packet.result;
    SignalSema(dbcSema);
    return result;
}
