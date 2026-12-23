typedef struct {
    int option;
    int port;
    int slot;
    int number;
    unsigned char name[16];
} scePad2SocketParam;

typedef struct {
    int option;
    int type;
    int port;
    int slot;
    int number;
    unsigned char name[16];
} Pad2SocketInfo;

typedef struct {
    int active;
    int pad04[3];
    void *addr;
    unsigned char pad14[0x334 - 0x14];
} Pad2Socket;

extern char D_00727FD8[];
extern Pad2Socket D_007525D0[];
extern void scePrintf(const char *fmt, ...);
extern int sceDbcCreateSocket(Pad2SocketInfo *info, void *addr, void *addr2);
extern int scePad2InitDmaDBuff(int socket);

int scePad2CreateSocket(scePad2SocketParam *param, void *addr)
{
    Pad2SocketInfo info;
    int socket;

    if ((unsigned int)addr & 0x3F) {
        scePrintf(D_00727FD8);
        return -1;
    }
    if (param != 0) {
        info.option = param->option;
        info.port = param->port;
        info.slot = param->slot;
        info.number = param->number;
        __builtin_memcpy(info.name, param->name, 16);
    } else {
        info.option = 0;
        info.port = 0;
        info.slot = 0;
        info.number = 0;
        info.name[0] = 0;
    }
    info.type = 1;
    info.option |= 1;
    socket = sceDbcCreateSocket(&info, addr, (char *)addr + 0x80);
    if (socket < 0) {
        return socket;
    }
    D_007525D0[socket].active = 1;
    D_007525D0[socket].addr = addr;
    scePad2InitDmaDBuff(socket);
    return socket;
}
