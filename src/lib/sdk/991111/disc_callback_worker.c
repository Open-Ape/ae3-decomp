#include "common.h"

typedef void (*DiscCallback)(int);
extern int callbackSema __asm__("D_0069A520");
extern int commandId __asm__("D_0069A560");
extern volatile int commandBusy __asm__("D_0069A534");
extern int callbackThread __asm__("D_0069A514");
extern int callbackActive __asm__("D_00745F94");
extern int traceLevel __asm__("D_0069A510");
extern int callbackCause __asm__("D_0069A564");
extern DiscCallback callback __asm__("D_00745F80");
extern void *callbackGp __asm__("D_00745F84");
extern const char callbackFormat[] __asm__("D_00721850");
int WaitSema(int);
void ExitDeleteThread(void);
void scePrintf(const char *, ...);

void _sceCd_cbLoop(void)
{
    for (;;) {
        DiscCallback target;
        WaitSema(callbackSema);
        if (commandId == -1) {
            commandBusy = 0;
            __asm__ volatile("" : : : "memory");
            commandId = 0;
            callbackThread = 0;
            callbackActive = 0;
            ExitDeleteThread();
        }
        if (traceLevel > 0)
            scePrintf(callbackFormat, callback, callbackCause);
        target = callback;
        if (target) {
            __asm__ volatile("" : : : "memory");
            if (callbackCause) {
                void *savedGp;
                __asm__ volatile("move %0,$gp\n\tlw $gp,%1"
                                 : "=&r"(savedGp) : "m"(callbackGp) : "memory");
                target(callbackCause);
                __asm__ volatile("move $gp,%0" : : "r"(savedGp));
            }
        }
        commandBusy = 0;
    }
}


typedef struct {
    int status;
    void (*entry)(void);
    void *stack;
    int stackSize;
    void *gp;
    int priority;
    int reserved[2];
    const char *name;
} ThreadParams;

extern ThreadParams threadParams __asm__("D_00745F98");
extern const char threadName[] __asm__("D_00721878");
int CreateThread(ThreadParams *);
int StartThread(int, void *);
int ChangeThreadPriority(int, int);

int sceCdInitEeCB(int priority, void *stack, int size)
{
    int created = 1;
    if (callbackThread == 0) {
        threadParams.stackSize = size;
        threadParams.entry = _sceCd_cbLoop;
        threadParams.stack = stack;
        threadParams.gp = NULL;
        threadParams.priority = priority;
        threadParams.name = threadName;
        callbackThread = CreateThread(&threadParams);
        StartThread(callbackThread, NULL);
    } else {
        ChangeThreadPriority(callbackThread, priority);
        created = 0;
    }
    return created;
}
