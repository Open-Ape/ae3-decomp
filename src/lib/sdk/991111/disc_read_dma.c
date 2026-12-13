#include "common.h"

int sceCdNcmdDiskReady(void);
int _sceCd_ncmd_prechk(int command);
int signalSema(int semaphore) __asm__("func_00435B00");
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void (*)(void *), volatile void *);
extern volatile int commandId __asm__("D_0069A560");
extern volatile int commandBusy __asm__("D_0069A534");
extern int commandSema __asm__("D_0069A528");
extern char discClient[] __asm__("D_0069B6D0");
typedef struct {
    u32 sector, count;
    void *destination;
    u8 retries, speed, pattern, padding;
    void *alignment;
    int *progress;
} ReadRequest;

extern ReadRequest readRequest __asm__("D_0069A600");
extern volatile unsigned int readFlags __asm__("D_0069A538");
extern u8 readEdges[144] __asm__("D_0069B600");
extern int readProgress __asm__("D_0069B6C0");
extern int debugLevel __asm__("D_0069A510");
extern const char readStartText[] __asm__("D_00721A80");
extern const char readEndText[] __asm__("D_00721A98");
int sdkPrintf(const char *, ...) __asm__("func_004387C8");
void _sceCd_cd_read_intr(void *);
void sceSifWriteBackDCache(void *, s32);
typedef struct { u8 retries, speed, pattern, padding; } ReadMode;

int sceCdRead(u32 sector, u32 count, void *destination, const ReadMode *mode)
{
    ReadRequest *params = &readRequest;
    int bytes;
    if (!(readFlags & 1) && sceCdNcmdDiskReady() == 6) return 0;
    if (!_sceCd_ncmd_prechk(4)) return 0;
    params->sector = sector;
    params->count = count;
    params->destination = destination;
    params->retries = mode->retries;
    params->speed = mode->speed;
    params->pattern = mode->pattern;
    params->alignment = readEdges;
    params->progress = &readProgress;
    switch (mode->pattern) {
    case 1: bytes = count * 2328; break;
    case 2: bytes = count * 2340; break;
    case 0: bytes = count * 2048; break;
    default: bytes = count * 2048; break;
    }
    readProgress = 0;
    if (!(readFlags & 2)) sceSifWriteBackDCache(destination, bytes);
    sceSifWriteBackDCache(readEdges, sizeof(readEdges));
    sceSifWriteBackDCache(params, sizeof(readRequest));
    sceSifWriteBackDCache(&readProgress, sizeof(readProgress));
    if (debugLevel > 0) sdkPrintf(readStartText);
    commandId = 1;
    commandBusy = 1;
    if (sceSifCallRpc(discClient, 1, 1, params, sizeof(readRequest), NULL, 0,
                      _sceCd_cd_read_intr, readEdges) < 0) {
        commandId = 0;
        /* Publish the cleared command before releasing the shared semaphore. */
        __asm__ volatile("" ::: "memory");
        commandBusy = 0;
        signalSema(commandSema);
        return 0;
    }
    if (debugLevel > 0) sdkPrintf(readEndText);
    return 1;
}
