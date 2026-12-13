#include "common.h"

int sceCdNcmdDiskReady(void);
int _sceCd_ncmd_prechk(int command);
int signalSema(int semaphore) __asm__("func_00435B00");
void discCommandEnded(void *) __asm__("func_003C51D0");
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void (*)(void *), volatile void *);

extern volatile int commandId __asm__("D_0069A560");
extern volatile int commandBusy __asm__("D_0069A534");
extern int commandSema __asm__("D_0069A528");
extern char discClient[] __asm__("D_0069B6D0");

int sceCdStandby(void)
{
    if (sceCdNcmdDiskReady() == 6)
        return 0;
    if (!_sceCd_ncmd_prechk(10))
        return 0;
    commandId = 5;
    commandBusy = 1;
    if (sceSifCallRpc(discClient, 6, 1, NULL, 0, NULL, 0,
                      discCommandEnded, &commandId) < 0) {
        commandId = 0;
        __asm__ volatile("" ::: "memory");
        commandBusy = 0;
        signalSema(commandSema);
        return 0;
    }
    return 1;
}

int sceCdStop(void)
{
    if (sceCdNcmdDiskReady() == 6)
        return 0;
    if (!_sceCd_ncmd_prechk(11))
        return 0;
    commandId = 6;
    commandBusy = 1;
    if (sceSifCallRpc(discClient, 7, 1, NULL, 0, NULL, 0,
                      discCommandEnded, &commandId) < 0) {
        commandId = 0;
        __asm__ volatile("" ::: "memory");
        commandBusy = 0;
        signalSema(commandSema);
        return 0;
    }
    return 1;
}
