/* EE memory-card client. An accepted asynchronous request keeps the semaphore until sceMcSync. */
#include "common.h"

typedef struct {
    struct {
        void *packet;
        u32 rpcId;
        int semaphore;
        u32 mode;
    } header;
    u32 command;
    void *sendBuffer, *callbackBuffer;
    void (*callback)(void *);
    void *callbackArgument;
    void *server;
} RpcClient;

typedef struct {
    int fd, port, slot, size, offset, origin;
    void *buffer, *parameter;
    unsigned char inlineData[16];
} CardRequest;

extern RpcClient cardClient __asm__("D_00758080");
extern CardRequest fileRequest __asm__("D_00758100");
extern int cardResult __asm__("D_00759640");
extern int requestSemaphore __asm__("D_0069E60C");
extern int pendingOperation __asm__("D_0069E608");

int pollSemaphore(int sema) __asm__("func_00435B30");
int signalSemaphore(int sema) __asm__("func_00435B00");
void cardRequestComplete(void *argument) __asm__("func_00413620");
int sceSifCallRpc(RpcClient *client, int command, int mode, void *send, int sendSize,
                  void *receive, int receiveSize, void (*complete)(void *), void *argument);

typedef struct {
    int port, slot, flags, maxEntries;
    void *table;
    char name[1024];
} PathRequest;

extern PathRequest pathRequest __asm__("D_00758130");
extern unsigned char readAlignment[192] __asm__("D_00758580");
extern char directoryBuffer[1024] __asm__("D_00758640");
void sceSifWriteBackDCache(void *address, int size);
char *strncpy(char *dest, const char *source, unsigned int limit);
void mceIntrReadFixAlign(void *alignment);
void mceStorePwd(void *dest);

typedef struct {
    unsigned char metadata[32];
    char name[32];
} CardFileInfo;

extern CardFileInfo fileInfo __asm__("D_007580C0");
void flushCache(int mode) __asm__("func_00435D60");
extern int *cardTypeOut __asm__("D_007580A8");
extern int *freeSpaceOut __asm__("D_007580AC");
extern int *formattedOut __asm__("D_007580B0");
void mceGetInfoApdx(void *buffer);

enum CardOperation {
    CARD_INFO = 1,
    CARD_OPEN = 2,
    CARD_CLOSE = 3,
    CARD_SEEK = 4,
    CARD_READ = 5,
    CARD_WRITE = 6,
    CARD_FLUSH = 10,
    CARD_CHDIR = 12,
    CARD_GET_DIR = 13,
    CARD_SET_INFO = 14,
    CARD_DELETE = 15,
    CARD_FORMAT = 16,
    CARD_UNFORMAT = 17,
    CARD_ENTRY_SPACE = 18,
    CARD_RENAME = 19,
    CARD_CHANGE_PRIORITY = 20,
    CARD_SLOT_MAX = 21,
    CARD_CHECK_NEW = 53
};

/* Both request packets share the same RPC client, result word and asynchronous mode. */
#define CALL_CARD_RPC(command, packet, callback, arg) \
    sceSifCallRpc(&cardClient, (command), 1, &(packet), sizeof(packet), \
                  &cardResult, sizeof(cardResult), (callback), (arg))

/* The EE accesses DMA results through its uncached alias. */
#define UNCACHED(ptr) ((void *)((u32)(ptr) | 0x20000000u))

extern int completionSemaphore __asm__("D_0069E610");
int signalFromInterrupt(int semaphore) __asm__("func_00435B10");
unsigned int strlen(const char *text);
void *memcpy(void *dest, const void *source, unsigned int length);
int debugPrint(const char *format, ...) __asm__("func_004387C8");
extern const char checkNewCardError[] __asm__("D_007289B8");

int sceMcClose(int fd)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    fileRequest.fd = fd;
    if (CALL_CARD_RPC(CARD_CLOSE, fileRequest, cardRequestComplete, NULL)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_CLOSE;
    return 0;
}

int sceMcFlush(int fd)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    fileRequest.fd = fd;
    if (CALL_CARD_RPC(CARD_FLUSH, fileRequest, cardRequestComplete, NULL)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_FLUSH;
    return 0;
}

int sceMcFormat(int port, int slot)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    fileRequest.port = port;
    fileRequest.slot = slot;
    if (CALL_CARD_RPC(CARD_FORMAT, fileRequest, cardRequestComplete, NULL)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_FORMAT;
    return 0;
}

int sceMcUnformat(int port, int slot)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    fileRequest.port = port;
    fileRequest.slot = slot;
    if (CALL_CARD_RPC(CARD_UNFORMAT, fileRequest, cardRequestComplete, NULL)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_UNFORMAT;
    return 0;
}

int sceMcSeek(int fd, int offset, int origin)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    fileRequest.fd = fd;
    fileRequest.offset = offset;
    fileRequest.origin = origin;
    if (CALL_CARD_RPC(CARD_SEEK, fileRequest, cardRequestComplete, NULL)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_SEEK;
    return 0;
}

int sceMcChangeThreadPriority(int priority)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    fileRequest.origin = priority;
    if (CALL_CARD_RPC(CARD_CHANGE_PRIORITY, fileRequest, cardRequestComplete, NULL)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_CHANGE_PRIORITY;
    return 0;
}

int sceMcRead(int fd, void *buffer, int count)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    fileRequest.fd = fd;
    fileRequest.buffer = buffer;
    fileRequest.size = count;
    fileRequest.parameter = readAlignment;
    sceSifWriteBackDCache(buffer, count);
    sceSifWriteBackDCache(readAlignment, sizeof(readAlignment));
    if (CALL_CARD_RPC(CARD_READ, fileRequest, mceIntrReadFixAlign, readAlignment)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_READ;
    return 0;
}

int sceMcGetEntSpace(int port, int slot, const char *path)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    if (!path || !*path) {
        signalSemaphore(requestSemaphore);
        return -210;
    }
    pathRequest.port = port;
    pathRequest.slot = slot;
    strncpy(pathRequest.name, path, sizeof(pathRequest.name) - 1);
    pathRequest.name[sizeof(pathRequest.name) - 1] = 0;
    if (CALL_CARD_RPC(CARD_ENTRY_SPACE, pathRequest, cardRequestComplete, NULL)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_ENTRY_SPACE;
    return 0;
}

int sceMcOpen(int port, int slot, const char *path, int flags)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    if (!path || !*path) {
        signalSemaphore(requestSemaphore);
        return -210;
    }
    strncpy(pathRequest.name, path, sizeof(pathRequest.name) - 1);
    pathRequest.name[sizeof(pathRequest.name) - 1] = 0;
    pathRequest.flags = flags;
    pathRequest.port = port;
    pathRequest.slot = slot;
    if (CALL_CARD_RPC(CARD_OPEN, pathRequest, cardRequestComplete, NULL)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_OPEN;
    return 0;
}

int sceMcDelete(int port, int slot, const char *path)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    if (!path || !*path) {
        signalSemaphore(requestSemaphore);
        return -210;
    }
    strncpy(pathRequest.name, path, sizeof(pathRequest.name) - 1);
    pathRequest.name[sizeof(pathRequest.name) - 1] = 0;
    pathRequest.port = port;
    pathRequest.slot = slot;
    pathRequest.flags = 0;
    if (CALL_CARD_RPC(CARD_DELETE, pathRequest, cardRequestComplete, NULL)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_DELETE;
    return 0;
}

int sceMcChdir(int port, int slot, const char *path, char *current)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    if (!path || !*path) {
        signalSemaphore(requestSemaphore);
        return -210;
    }
    pathRequest.port = port;
    pathRequest.slot = slot;
    pathRequest.table = directoryBuffer;
    strncpy(pathRequest.name, path, sizeof(pathRequest.name) - 1);
    pathRequest.name[sizeof(pathRequest.name) - 1] = 0;
    sceSifWriteBackDCache(directoryBuffer, sizeof(directoryBuffer));
    if (CALL_CARD_RPC(CARD_CHDIR, pathRequest, mceStorePwd, current)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_CHDIR;
    return 0;
}

int sceMcGetDir(int port, int slot, const char *path, int flags, int maxEntries, CardFileInfo *table)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    if (!path || !*path) {
        signalSemaphore(requestSemaphore);
        return -210;
    }
    pathRequest.port = port;
    pathRequest.slot = slot;
    pathRequest.flags = flags;
    pathRequest.maxEntries = maxEntries;
    pathRequest.table = table;
    strncpy(pathRequest.name, path, sizeof(pathRequest.name) - 1);
    pathRequest.name[sizeof(pathRequest.name) - 1] = 0;
    if (maxEntries >= 0)
        sceSifWriteBackDCache(table, maxEntries * sizeof(*table));
    if (CALL_CARD_RPC(CARD_GET_DIR, pathRequest, cardRequestComplete, NULL)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_GET_DIR;
    return 0;
}

int sceMcRename(int port, int slot, const char *path, const char *newName)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    if (!path || !*path || !newName) {
        signalSemaphore(requestSemaphore);
        return -210;
    }
    pathRequest.port = port;
    pathRequest.slot = slot;
    pathRequest.flags = 16;
    strncpy(pathRequest.name, path, sizeof(pathRequest.name) - 1);
    pathRequest.name[sizeof(pathRequest.name) - 1] = 0;
    strncpy(fileInfo.name, newName, sizeof(fileInfo.name));
    pathRequest.table = &fileInfo;
    flushCache(0);
    if (CALL_CARD_RPC(CARD_SET_INFO, pathRequest, cardRequestComplete, NULL)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_RENAME;
    return 0;
}

int sceMcGetInfo(int port, int slot, int *type, int *freeSpace, int *formatted)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    fileRequest.port = port;
    fileRequest.slot = slot;
    fileRequest.parameter = readAlignment;
    if (type)
        fileRequest.origin = 1;
    else
        fileRequest.origin = 0;
    if (freeSpace)
        fileRequest.offset = 1;
    else
        fileRequest.offset = 0;
    if (formatted)
        fileRequest.size = 1;
    else
        fileRequest.size = 0;
    cardTypeOut = type;
    freeSpaceOut = freeSpace;
    formattedOut = formatted;
    sceSifWriteBackDCache(readAlignment, sizeof(readAlignment));
    if (CALL_CARD_RPC(CARD_INFO, fileRequest, mceGetInfoApdx, readAlignment)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_INFO;
    return 0;
}

int sceMcSetFileInfo(int port, int slot, const char *path, const CardFileInfo *info, int flags)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    if (!path || !*path) {
        signalSemaphore(requestSemaphore);
        return -210;
    }
    flags &= 7;
    pathRequest.port = port;
    pathRequest.slot = slot;
    pathRequest.flags = flags;
    fileInfo = *info;
    pathRequest.table = &fileInfo;
    strncpy(pathRequest.name, path, sizeof(pathRequest.name) - 1);
    pathRequest.name[sizeof(pathRequest.name) - 1] = 0;
    flushCache(0);
    if (CALL_CARD_RPC(CARD_SET_INFO, pathRequest, cardRequestComplete, NULL)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_SET_INFO;
    return 0;
}


int sceMcGetSlotMax(int port)
{
    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    fileRequest.port = port;
    if (sceSifCallRpc(&cardClient, CARD_SLOT_MAX, 0, &fileRequest, sizeof(fileRequest),
                      &cardResult, sizeof(cardResult), NULL, NULL)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    signalSemaphore(requestSemaphore);
    return cardResult;
}

int sceMcUdCheckNewCard(void)
{
    if (sceSifCallRpc(&cardClient, CARD_CHECK_NEW, 0, &fileRequest, sizeof(fileRequest),
                      &cardResult, sizeof(cardResult), cardRequestComplete, NULL)) {
        debugPrint(checkNewCardError);
        return -91;
    }
    return cardResult;
}

void mceGetInfoApdx(void *buffer)
{
    const int *result = UNCACHED(buffer);
    if (cardTypeOut) *cardTypeOut = result[0];
    if (freeSpaceOut) *freeSpaceOut = result[1];
    if (formattedOut) *formattedOut = result[36];
    signalFromInterrupt(completionSemaphore);
}

void mceStorePwd(void *out)
{
    char *dest = out;
    if (dest) {
        const char *path = UNCACHED(directoryBuffer);
        unsigned int length = strlen(path) < 1024 ? strlen(path) : 1023;
        memcpy(dest, UNCACHED(directoryBuffer), length);
        dest[length] = 0;
    }
    signalFromInterrupt(completionSemaphore);
}

typedef struct {
    int leadingSize, trailingSize;
    unsigned char *leadingDest, *trailingDest;
    unsigned char leading[64], trailing[64];
} ReadEdges;

void mceIntrReadFixAlign(void *alignment)
{
    ReadEdges *edges = UNCACHED(alignment);
    int i;
    if (edges->leadingSize) {
        unsigned char *dest = edges->leadingDest;
        unsigned char *uncached = UNCACHED(dest);
        for (i = 0; i < edges->leadingSize; ++i) {
            unsigned char value = edges->leading[i];
            *dest++ = value;
            *uncached++ = value;
        }
    }
    if (edges->trailingSize) {
        unsigned char *dest = edges->trailingDest;
        unsigned char *uncached = UNCACHED(dest);
        for (i = 0; i < edges->trailingSize; ++i) {
            unsigned char value = edges->trailing[i];
            *dest++ = value;
            *uncached++ = value;
        }
    }
    signalFromInterrupt(completionSemaphore);
}

int sceMcWrite(int fd, unsigned char *buffer, int count)
{
    u32 i;

    if (!cardClient.server)
        return -100;
    if (pollSemaphore(requestSemaphore) < 0)
        return -200;
    fileRequest.fd = fd;
    if (count <= 16) {
        fileRequest.origin = count;
        fileRequest.size = 0;
        fileRequest.buffer = NULL;
    } else {
        /* Only bytes preceding the first aligned DMA block travel inline. */
        int prefix = ((u32)(buffer - 1) & ~15u) - ((unsigned long)(u32)buffer - 16);
        fileRequest.size = count - prefix;
        fileRequest.origin = prefix;
        fileRequest.buffer = buffer + prefix;
    }
    for (i = 0; i < (u32)fileRequest.origin; ++i)
        fileRequest.inlineData[i] = buffer[i];
    flushCache(0);
    if (CALL_CARD_RPC(CARD_WRITE, fileRequest, cardRequestComplete, NULL)) {
        signalSemaphore(requestSemaphore);
        return -91;
    }
    pendingOperation = CARD_WRITE;
    return 0;
}
