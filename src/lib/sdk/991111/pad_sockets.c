#include "common.h"

typedef struct {
    int active, linked, reserved, state, reserved10;
    u8 buttonOrder[0x320];
} PadSocket;
extern PadSocket sockets[16] __asm__("D_007525D0");
extern int initialized __asm__("D_0069E2C0");
int closeSocket(int socket) __asm__("func_004071A8");
int scePad2DeleteSocket(int socket);

typedef struct {
    u8 reserved[2], offset, size;
    int ready;
    u8 reserved8[0x14];
    u8 data[0];  /* Variable-length profile payload. */
} ButtonProfile;
int scePad2GetState(int socket);
int scePad2LinkDriver(int socket);
ButtonProfile *getProfile(int socket) __asm__("func_00405C00");
void *memcpy(void *, const void *, u32);
void scePad2SetButtonOrder(const u8 *profile, void *order);

int scePad2DeleteSocket(int socket)
{
    int result = closeSocket(socket);
    if (result < 0)
        return result;
    sockets[socket].active = 0;
    sockets[socket].linked = 0;
    sockets[socket].state = 0;
    return 1;
}

int scePad2End(void)
{
    int i, result;
    initialized = 0;
    for (i = 0; i < 16; i++) {
        if (sockets[i].active) {
            result = scePad2DeleteSocket(i);
            if (result < 0)
                return result;
        }
    }
    return 1;
}

int scePad2GetButtonProfile(int socket, void *out)
{
    ButtonProfile *profile;
    int size;
    scePad2GetState(socket);
    if (!sockets[socket].linked && scePad2LinkDriver(socket) < 0)
        return -1;
    profile = getProfile(socket);
    size = profile->size;
    if (size && profile->data) {
        memcpy(out, profile->data + profile->offset, size);
        scePad2SetButtonOrder(profile->data + profile->offset, sockets[socket].buttonOrder);
    }
    if (!profile->ready)
        return -1;
    return profile->size;
}
