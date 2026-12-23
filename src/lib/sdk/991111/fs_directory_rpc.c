#include "common.h"

typedef struct {
    s32 count, max_count, init_count, wait_threads;
    u32 attr, option;
} SemaParam;

typedef struct {
    s32 fd, mode, reserved[2];
} Iob;

typedef struct {
    s32 sema;
    void *rbuf;
    s32 rsize;
} Reply;

typedef struct { Reply reply; s32 fd, reserved; } CloseRpc;
typedef struct { Reply reply; s32 fd; void *entry; s32 reserved[3]; } ReadDirectoryRpc;
typedef struct { Reply reply; void *driver; } AddDriverRpc;
typedef struct { Reply reply; char name[1024]; } PathRpc;
typedef struct { Reply reply; char name[1024], target[1024]; } TwoPathRpc;
typedef struct { Reply reply; u32 size; char *out; char name[1024]; } ReadLinkRpc;

/* The file server reuses one aligned send area for these wire formats. */
typedef struct { Reply reply; char name[1024], target[1024]; u8 data[1024]; s32 size; } FormatRpc;
typedef struct { Reply reply; char name[1024], target[1024]; u8 data[1024]; s32 flags, size; } MountRpc;

typedef struct { Reply reply; s32 fd; void *buffer; s32 length, reserved, iob; } ReadFileRpc;
typedef struct {
    Reply reply;
    s32 fd;
    void *buffer;
    s32 length, prefixLength;
    u8 prefix[16];
    s32 iob;
} WriteFileRpc;
typedef struct { Reply reply; s32 fd; long long offset; s32 whence, iob; } Seek64Rpc;

typedef struct {
    Reply reply;
    char name[1024];
    u8 input[1024];
    int command;
    u32 inputSize;
    void *output;
    u32 outputSize;
} DeviceRpc;
typedef struct { u8 bytes[1024]; } IoctlPayload;
typedef struct {
    Reply reply;
    int fd, command;
    IoctlPayload payload;
    u32 reserved[2], length;
} IoctlRpc;
typedef union {
    IoctlRpc ioctl;
    DeviceRpc device;
    ReadFileRpc readFile;
    WriteFileRpc writeFile;
    Seek64Rpc seek64;
    FormatRpc format;
    MountRpc mount;
    CloseRpc close;
    ReadDirectoryRpc read;
    AddDriverRpc driver;
    PathRpc path;
    TwoPathRpc paths;
    ReadLinkRpc link;
    u32 config[2];
    unsigned char bytes[0x80c];
} FsRequest;
extern FsRequest request __asm__("D_0076BFC0");
extern s32 initialized __asm__("D_006A181C");
extern u8 client[] __asm__("D_0076D6C0");
extern s32 response[] __asm__("D_0076CC00");
extern s32 D_006A1828;
extern s32 asyncSema __asm__("D_006A182C");
extern volatile s32 asyncRequests[32] __asm__("D_006A1798");
extern Iob D_0076D4C0[];

Iob *get_iob(s32 fd);
Iob *new_iob(void);
s32 sceFsInit(void);
s32 use_iob_cnt(void);
s32 _fs_version(void);
s32 _sceFsWaitS(s32 command);
s32 _sceFsSigSema(void);
s32 CreateSema(SemaParam *);
s32 DeleteSema(s32);
s32 WaitSema(s32);
s32 SignalSema(s32);
s32 sceFsSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);
void sceSifWriteBackDCache(void *, s32);

extern const char readFileSemaName[] __asm__("D_0072B6B8");
extern const char writeFileSemaName[] __asm__("D_0072B6D0");
extern const char seek64SemaName[] __asm__("D_0072B820");
extern const char deviceSemaName[] __asm__("D_0072B838");
extern const char closeSemaName[] __asm__("D_0072B778");
extern const char readSemaName[] __asm__("D_0072B790");
extern const char addDriverSemaName[] __asm__("D_0072B760");
extern const char pathSemaName[] __asm__("D_0072B718");
extern const char linkSemaName[] __asm__("D_0072B850");
extern const char readlinkSemaName[] __asm__("D_0072B868");
extern const char renameSemaName[] __asm__("D_0072B7D8");
extern const char formatSemaName[] __asm__("D_0072B748");
extern const char mountSemaName[] __asm__("D_0072B808");

/* Copy until the first terminator or the end of the request's 1024-byte path field. */
#define COPY_PATH_BYTES(dest, source, i) \
    for ((i) = 0; (i) < 1024; (i)++) { \
        if (((dest)[i] = (source)[i]) == 0) { \
            break; \
        } \
    }

s32 sceDclose(s32 fd) {
    CloseRpc *rd = &request.close;
    Iob *iob;
    SemaParam sp;
    s32 result;
    s32 sema;
    s32 ok;

    iob = get_iob(fd);
    _sceFsWaitS(10);
    if (initialized == 0 || iob == NULL || iob->mode == 0) {
        _sceFsSigSema();
        return -9;
    }
    rd->fd = iob->fd;
    sp.max_count = 1;
    sp.option = (u32)closeSemaName;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    rd->reply.sema = sema;
    rd->reply.rbuf = &result;
    rd->reply.rsize = 4;
    if (sceFsSifCallRpc(client, 10, 0, rd, 0x14, response, 4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    iob->mode = 0;
    ok = *(s32 *)((u32)response | 0x20000000);
    _sceFsSigSema();
    if (ok == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    if (result < 0) {
        return result;
    }
    return 0;
}

s32 sceDread(s32 fd, void *entry) {
    ReadDirectoryRpc *rd = &request.read;
    Iob *iob;
    SemaParam sp;
    s32 result;
    s32 sema;
    s32 ok;

    iob = get_iob(fd);
    _sceFsWaitS(11);
    if (initialized == 0 || iob == NULL || iob->mode == 0) {
        _sceFsSigSema();
        return -9;
    }
    rd->fd = iob->fd;
    rd->entry = entry;
    sp.max_count = 1;
    sp.option = (u32)readSemaName;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    rd->reply.sema = sema;
    rd->reply.rbuf = &result;
    rd->reply.rsize = 4;
    if (sceFsSifCallRpc(client, 11, 0, rd, sizeof(*rd), response, 4, 0, 0, 0) < 0) {
        WaitSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ok = *(s32 *)((u32)response | 0x20000000);
    _sceFsSigSema();
    if (ok == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

s32 sceAddDrv(void *driver) {
    AddDriverRpc *rd = &request.driver;
    SemaParam sp;
    s32 result;
    s32 sema;
    s32 ok;

    _sceFsWaitS(15);
    if (!initialized) {
        sceFsInit();
    }
    rd->driver = driver;
    sp.max_count = 1;
    sp.option = (u32)addDriverSemaName;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    rd->reply.sema = sema;
    rd->reply.rbuf = &result;
    rd->reply.rsize = 4;
    if (sceFsSifCallRpc(client, 15, 0, rd, sizeof(*rd), response, 4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ok = *(s32 *)((u32)response | 0x20000000);
    _sceFsSigSema();
    if (ok == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

s32 _sceCallCode(const char *name, s32 code) {
    PathRpc *rd = &request.path;
    SemaParam sp;
    s32 result;
    s32 sema;
    s32 ok;
    s32 i;

    _sceFsWaitS(code);
    if (initialized == 0) {
        sceFsInit();
    }
    COPY_PATH_BYTES(rd->name, name, i)
    if (i == 0x400) {
        rd->name[0x3FF] = 0;
        i = 0x3FF;
    }
    sp.max_count = 1;
    sp.option = (u32)pathSemaName;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    rd->reply.rbuf = &result;
    rd->reply.sema = sema;
    rd->reply.rsize = 4;
    if (sceFsSifCallRpc(client, code, 0, &request, i + 0xD, response, 4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ok = *(s32 *)((u32)response | 0x20000000);
    _sceFsSigSema();
    if (ok == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

s32 sceDopen(const char *path) {
    Iob *iob;
    s32 result;
    _sceFsWaitS(9);
    if (!initialized)
        sceFsInit();
    _sceFsSigSema();
    iob = new_iob();
    if (!iob)
        return -19;
    result = _sceCallCode(path, 9);
    if (result < 0) {
        WaitSema(D_006A1828);
        iob->mode = 0;
        SignalSema(D_006A1828);
        return result;
    }
    {
        WaitSema(D_006A1828);
        iob->fd = result;
        result = iob - D_0076D4C0;
        SignalSema(D_006A1828);
    }
    return result;
}

s32 sceSymlink(const char *name, const char *target) {
    TwoPathRpc *rd = &request.paths;
    SemaParam sp;
    s32 result;
    s32 sema;
    s32 ok;
    s32 i;

    _sceFsWaitS(0x11);
    if (initialized == 0) {
        sceFsInit();
    }
    COPY_PATH_BYTES(rd->name, name, i)
    if (i == 0x400) {
        rd->name[0x3FF] = 0;
    }
    COPY_PATH_BYTES(rd->target, target, i)
    if (i == 0x400) {
        rd->target[0x3FF] = 0;
    }
    sp.max_count = 1;
    sp.option = (u32)linkSemaName;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    rd->reply.rbuf = &result;
    rd->reply.sema = sema;
    rd->reply.rsize = 4;
    if (sceFsSifCallRpc(client, 0x18, 0, &request, sizeof(*rd), response, 4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ok = *(s32 *)((u32)response | 0x20000000);
    _sceFsSigSema();
    if (ok == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

s32 sceRename(const char *name, const char *target) {
    TwoPathRpc *rd = &request.paths;
    SemaParam sp;
    s32 result;
    s32 sema;
    s32 ok;
    s32 i;

    _sceFsWaitS(0x11);
    if (initialized == 0) {
        sceFsInit();
    }
    COPY_PATH_BYTES(rd->name, name, i)
    if (i == 0x400) {
        rd->name[0x3FF] = 0;
    }
    COPY_PATH_BYTES(rd->target, target, i)
    if (i == 0x400) {
        rd->target[0x3FF] = 0;
    }
    sp.max_count = 1;
    sp.option = (u32)renameSemaName;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    rd->reply.rbuf = &result;
    rd->reply.sema = sema;
    rd->reply.rsize = 4;
    sceSifWriteBackDCache(&request, sizeof(*rd));
    if (sceFsSifCallRpc(client, 0x11, 0, &request, sizeof(*rd), response, 4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ok = *(s32 *)((u32)response | 0x20000000);
    _sceFsSigSema();
    if (ok == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

s32 sceReadlink(const char *name, char *out, u32 size) {
    ReadLinkRpc *rd = &request.link;
    SemaParam sp;
    s32 result;
    s32 sema;
    s32 ok;
    s32 i;

    _sceFsWaitS(0x11);
    if (initialized == 0) {
        sceFsInit();
    }
    COPY_PATH_BYTES(rd->name, name, i)
    if (i == 0x400) {
        rd->name[0x3FF] = 0;
    }
    if (size >= 0x400)
        size = 0x3FF;
    rd->out = out;
    rd->size = size;
    sceSifWriteBackDCache(out, size);
    sp.max_count = 1;
    sp.option = (u32)readlinkSemaName;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    rd->reply.rbuf = &result;
    rd->reply.sema = sema;
    rd->reply.rsize = 4;
    if (sceFsSifCallRpc(client, 0x19, 0, &request, 0x80C, response, 4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ok = *(s32 *)((u32)response | 0x20000000);
    _sceFsSigSema();
    if (ok == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

s32 sceFsSetIopPrio(s32 priority) {
    s32 ok;
    _sceFsWaitS(0xFD);
    if (initialized == 0)
        sceFsInit();
    if (_fs_version()) {
        _sceFsSigSema();
        return -65540;
    }
    if (use_iob_cnt()) {
        _sceFsSigSema();
        return -16;
    }
    request.config[0] = priority;
    if (sceFsSifCallRpc(client, 0xFD, 0, request.config, 8, response, 4, 0, 0, 0) < 0) {
        _sceFsSigSema();
        return -11;
    }
    ok = *(s32 *)((u32)response | 0x20000000);
    _sceFsSigSema();
    return ok;
}

s32 sceFsSetIopBuf(u32 bytes, u32 count) {
    s32 ok;
    _sceFsWaitS(0xFE);
    if (initialized == 0)
        sceFsInit();
    if (_fs_version()) {
        _sceFsSigSema();
        return -65540;
    }
    if (use_iob_cnt()) {
        _sceFsSigSema();
        return -16;
    }
    if ((bytes & 0x3FFF) || !bytes || bytes >= 0x100000 || !count || count > 32) {
        _sceFsSigSema();
        return -22;
    }
    request.config[0] = bytes;
    request.config[1] = count;
    if (sceFsSifCallRpc(client, 0xFE, 0, request.config, 8, response, 4, 0, 0, 0) < 0) {
        _sceFsSigSema();
        return -11;
    }
    ok = *(s32 *)((u32)response | 0x20000000);
    _sceFsSigSema();
    return ok;
}

s32 sceFormat(const char *name, const char *target, const u8 *options, s32 size) {
    FormatRpc *rd = &request.format;
    SemaParam sp;
    s32 result;
    s32 sema;
    s32 ok;
    s32 i;

    _sceFsWaitS(0xe);
    if (initialized == 0) {
        sceFsInit();
    }
    COPY_PATH_BYTES(rd->name, name, i)
    if (i == 0x400) {
        rd->name[0x3FF] = 0;
    }
    if (!target) {
        rd->target[0] = 0;
    } else {
        COPY_PATH_BYTES(rd->target, target, i)
        if (i == 0x400) {
            rd->target[0x3FF] = 0;
        }
    }
    if (size > 1024) {
        _sceFsSigSema();
        return -7;
    }
    for (i = 0; i < size; ++i)
        rd->data[i] = options[i];
    rd->size = size;
    sp.max_count = 1;
    sp.option = (u32)formatSemaName;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    rd->reply.rbuf = &result;
    rd->reply.sema = sema;
    rd->reply.rsize = 4;
    sceSifWriteBackDCache(&request, sizeof(*rd));
    if (sceFsSifCallRpc(client, 0xe, 0, &request, sizeof(*rd), response, 4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ok = *(s32 *)((u32)response | 0x20000000);
    _sceFsSigSema();
    if (ok == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

s32 sceMount(const char *name, const char *target, s32 flags, const u8 *options, s32 size) {
    MountRpc *rd = &request.mount;
    SemaParam sp;
    s32 result;
    s32 sema;
    s32 ok;
    s32 i;

    _sceFsWaitS(0x14);
    if (initialized == 0) {
        sceFsInit();
    }
    COPY_PATH_BYTES(rd->name, name, i)
    if (i == 0x400) {
        rd->name[0x3FF] = 0;
    }
    COPY_PATH_BYTES(rd->target, target, i)
    if (i == 0x400) {
        rd->target[0x3FF] = 0;
    }
    if (size > 1024) {
        _sceFsSigSema();
        return -7;
    }
    for (i = 0; i < size; ++i)
        rd->data[i] = options[i];
    rd->size = size;
    rd->flags = flags;
    sp.max_count = 1;
    sp.option = (u32)mountSemaName;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    rd->reply.rbuf = &result;
    rd->reply.sema = sema;
    rd->reply.rsize = 4;
    sceSifWriteBackDCache(&request, sizeof(*rd));
    if (sceFsSifCallRpc(client, 0x14, 0, &request, sizeof(*rd), response, 4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ok = *(s32 *)((u32)response | 0x20000000);
    _sceFsSigSema();
    if (ok == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

int sceRead(int fd, void *buffer, int length)
{
    ReadFileRpc *arg = &request.readFile;
    int mode;
    Iob *iob;
    SemaParam sp;
    int result;
    int sema;
    int flags;
    int i;
    int ret;

    iob = get_iob(fd);
    _sceFsWaitS(2);
    if (initialized == 0 || iob == 0 || (mode = iob->mode) == 0) {
        _sceFsSigSema();
        return -9;
    }
    arg->fd = iob->fd;
    arg->buffer = buffer;
    arg->length = length;
    arg->iob = iob - D_0076D4C0;
    sp.max_count = 1;
    sp.init_count = 0;
    sp.option = (u32)readFileSemaName;
    sema = CreateSema(&sp);
    flags = mode;
    arg->reply.sema = sema;
    arg->reply.rbuf = &result;
    arg->reply.rsize = 4;
    if (flags & 0x8000) {
        WaitSema(asyncSema);
        for (i = 0; i < 32; i++) {
            if (asyncRequests[i] == -1) {
                asyncRequests[i] = arg->reply.sema;
                arg->reply.sema = -arg->reply.sema;
                break;
            }
        }
        SignalSema(asyncSema);
    }
    if (!(mode & 0x20000000))
        sceSifWriteBackDCache(buffer, length);
    sceSifWriteBackDCache(arg, sizeof(*arg));
    if (sceFsSifCallRpc(client, 2, 0, &request, sizeof(*arg), response, 4, 0, 0, flags & 0x8000) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ret = *(int *)((u32)response | 0x20000000);
    _sceFsSigSema();
    if (ret == 0) {
        DeleteSema(sema);
        return -11;
    }
    if (flags & 0x8000) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

int sceWrite(int fd, unsigned char *buffer, int length)
{
    WriteFileRpc *arg = &request.writeFile;
    int mode;
    Iob *iob;
    SemaParam sp;
    int result;
    int sema;
    int flags;
    int i;
    int j;
    int ret;
    int prefix;

    iob = get_iob(fd);
    _sceFsWaitS(3);
    if (initialized == 0 || iob == 0 || (mode = iob->mode) == 0) {
        _sceFsSigSema();
        return -9;
    }
    arg->fd = iob->fd;
    arg->length = length;
    arg->buffer = buffer;
    arg->iob = iob - D_0076D4C0;
    sp.max_count = 1;
    sp.init_count = 0;
    sp.option = (u32)writeFileSemaName;
    sema = CreateSema(&sp);
    flags = mode;
    arg->reply.sema = sema;
    arg->reply.rbuf = &result;
    arg->reply.rsize = 4;
    if (flags & 0x8000) {
        WaitSema(asyncSema);
        for (i = 0; i < 32; i++) {
            if (asyncRequests[i] == -1) {
                asyncRequests[i] = arg->reply.sema;
                arg->reply.sema = -arg->reply.sema;
                break;
            }
        }
        SignalSema(asyncSema);
    }
    if (((u32)buffer & 15) == 0)
        prefix = 0;
    else
        prefix = ((u32)buffer >> 4 << 4) - ((unsigned long)(u32)buffer - 16);
    if (length < prefix)
        prefix = length;
    if (!(mode & 0x20000000))
        sceSifWriteBackDCache(buffer, length);
    buffer = (unsigned char *)((u32)buffer | 0x20000000);
    arg->prefixLength = prefix;
    for (j = 0; j < prefix; ++j)
        arg->prefix[j] = buffer[j];
    if (sceFsSifCallRpc(client, 3, 0, &request, sizeof(*arg), response, 4, 0, 0, flags & 0x8000) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ret = *(int *)((u32)response | 0x20000000);
    _sceFsSigSema();
    if (ret == 0) {
        DeleteSema(sema);
        return -11;
    }
    if (flags & 0x8000) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

long long sceLseek64(int fd, long long offset, int whence)
{
    Seek64Rpc *arg = &request.seek64;
    int mode;
    Iob *iob;
    SemaParam sp;
    long long result;
    int sema;
    int flags;
    int i;
    int ret;

    iob = get_iob(fd);
    _sceFsWaitS(0x16);
    if (initialized == 0 || iob == 0 || (mode = iob->mode) == 0) {
        _sceFsSigSema();
        return -9;
    }
    arg->fd = iob->fd;
    arg->offset = offset;
    arg->whence = whence;
    arg->iob = iob - D_0076D4C0;
    sp.max_count = 1;
    sp.init_count = 0;
    sp.option = (u32)seek64SemaName;
    sema = CreateSema(&sp);
    flags = mode;
    arg->reply.sema = sema;
    arg->reply.rbuf = &result;
    arg->reply.rsize = 8;
    if (flags & 0x8000) {
        WaitSema(asyncSema);
        for (i = 0; i < 32; i++) {
            if (asyncRequests[i] == -1) {
                asyncRequests[i] = arg->reply.sema;
                arg->reply.sema = -arg->reply.sema;
                break;
            }
        }
        SignalSema(asyncSema);
    }
    if (sceFsSifCallRpc(client, 0x16, 0, &request, sizeof(*arg), response, 4, 0, 0, flags & 0x8000) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ret = *(int *)((u32)response | 0x20000000);
    _sceFsSigSema();
    if (ret == 0) {
        DeleteSema(sema);
        return -11;
    }
    if (flags & 0x8000) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

s32 sceDevctl(const char *name, int command, const unsigned char *input, u32 inputSize, void *output, u32 outputSize) {
    DeviceRpc *rd = &request.device;
    SemaParam sp;
    s32 result;
    s32 sema;
    s32 ok;
    s32 rpcCommand;
    s32 i;

    _sceFsWaitS(0x17);
    if (initialized == 0) {
        sceFsInit();
    }
    COPY_PATH_BYTES(rd->name, name, i)
    if (i == 0x400) {
        rd->name[0x3FF] = 0;
    }
    if (inputSize > 1024 || outputSize > 1024) {
        _sceFsSigSema();
        return -22;
    }
    if (command == 0x4601) {
        const u32 *parameters = (const u32 *)input;
        if (parameters[1] == 0) {
            _sceFsSigSema();
            return 0;
        }
        if (parameters[3] == 0) {
            _sceFsSigSema();
            return -22;
        }
    }
    for (i = 0; i < inputSize; i++)
        rd->input[i] = input[i];
    rd->inputSize = inputSize;
    rd->command = command;
    sp.max_count = 1;
    sp.option = (u32)deviceSemaName;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    rd->reply.rbuf = &result;
    rd->reply.sema = sema;
    rd->reply.rsize = 4;
    rd->output = output;
    rd->outputSize = outputSize;
    if (command == 0x4601) {
        const u32 *transfer = (const u32 *)input;
        sceSifWriteBackDCache((void *)transfer[2], transfer[1] * transfer[3]);
        rpcCommand = 0x1c;
    } else {
        rpcCommand = 0x17;
    }
    sceSifWriteBackDCache(&request, sizeof(*rd));
    if (sceFsSifCallRpc(client, rpcCommand, 0, &request, sizeof(*rd), response, 4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ok = *(s32 *)((u32)response | 0x20000000);
    _sceFsSigSema();
    if (ok == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

typedef void (*PowerHandler)(void *);
typedef struct { PowerHandler handler; void *argument; } PowerRecord;
extern PowerRecord powerOff __asm__("D_0076D740");
extern void *savedGp __asm__("D_0076D780");
int DIntr(void);
int EIntr(void);

PowerHandler scePowerOffHandler(PowerHandler callback, void *argument)
{
    PowerRecord *record = &powerOff;
    PowerHandler previous;
    register void *gp __asm__("$28");
    int enabled;
    _sceFsWaitS(27);
    if (!initialized)
        sceFsInit();
    enabled = DIntr();
    previous = record->handler;
    record->argument = argument;
    record->handler = callback;
    savedGp = gp;
    if (enabled)
        EIntr();
    _sceFsSigSema();
    return previous;
}

int _sceFsIobSemaMK(void);

s32 use_iob_cnt(void)
{
    Iob *iob;
    s32 count = 0;
    _sceFsIobSemaMK();
    WaitSema(D_006A1828);
    for (iob = D_0076D4C0; iob < D_0076D4C0 + 32; iob++) {
        if (iob->mode)
            ++count;
    }
    SignalSema(D_006A1828);
    return count;
}

extern s32 *ioctlResult __asm__("D_0076BF88");
extern int ringSlot __asm__("D_006A1818");
typedef struct { u8 bytes[0x440]; } IoReplySlot;
extern IoReplySlot ioReplies[] __asm__("D_0076CC50");
extern const char ioctlSemaName[] __asm__("D_0072B6E8");
s32 sceIoctl(int fd, int command, void *argument)
{
    enum { POLL_ASYNC = 1 };
    int pending = POLL_ASYNC;
    IoctlRpc *rd = &request.ioctl;
    s32 **slot = &ioctlResult;
    Iob *iob;
    SemaParam sp;
    s32 result, sema, ok, i;
    iob = get_iob(fd);
    _sceFsWaitS(5);
    __asm__("" : : "r"(pending));
    *slot = argument;
    {
        register int started __asm__("$3") = initialized;
        __asm__("" : "+r"(started));
        if (!started)
            sceFsInit();
    }
    if (!iob || !iob->mode) {
        _sceFsSigSema();
        return -9;
    }
    rd->reserved[0] = 0;
    rd->reserved[1] = 0;
    switch (command) {
    case POLL_ASYNC:
        WaitSema(asyncSema);
        for (i = 0; i < 32; ++i) {
            if (asyncRequests[i] != -1)
                break;
        }
        if (i == 32)
            *ioctlResult = 0;
        else
            *ioctlResult = 1;
        SignalSema(asyncSema);
        _sceFsSigSema();
        return 0;
    case 2:
        *(s32 *)argument = *(s32 *)((u32)&ioReplies[ringSlot] | 0x20000000);
        _sceFsSigSema();
        return 0;
    case 3:
        *(s64 *)argument = *(s64 *)((u32)&ioReplies[ringSlot] | 0x20000000);
        _sceFsSigSema();
        return 0;
    }
    rd->fd = iob->fd;
    rd->command = command;
    if (!argument) {
        rd->length = 0;
    } else {
        rd->length = sizeof(rd->payload);
        rd->payload = *(const IoctlPayload *)argument;
    }
    sp.max_count = 1;
    sp.option = (u32)ioctlSemaName;
    sp.init_count = 0;
    sema = CreateSema(&sp);
    rd->reply.sema = sema;
    rd->reply.rbuf = &result;
    rd->reply.rsize = 4;
    sceSifWriteBackDCache(&request, sizeof(*rd));
    if (sceFsSifCallRpc(client, 5, 0, &request, sizeof(*rd), response, 4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ok = *(s32 *)((u32)response | 0x20000000);
    _sceFsSigSema();
    if (ok == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}
