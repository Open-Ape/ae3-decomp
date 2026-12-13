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
int waitCallbackSema(int) __asm__("func_00435B20");
void exitCallbackThread(void) __asm__("func_00435920");
int traceCallback(const char *, ...) __asm__("func_004387C8");

void func_003C5270(void)
{
    for (;;) {
        DiscCallback target;
        waitCallbackSema(callbackSema);
        if (commandId == -1) {
            commandBusy = 0;
            __asm__ volatile("" : : : "memory");
            commandId = 0;
            callbackThread = 0;
            callbackActive = 0;
            exitCallbackThread();
        }
        if (traceLevel > 0)
            traceCallback(callbackFormat, callback, callbackCause);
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
int createThread(ThreadParams *) __asm__("func_004358E0");
int StartThread(int, void *);
int changePriority(int, int) __asm__("func_00435970");

int func_003C5340(int priority, void *stack, int size)
{
    int created = 1;
    if (callbackThread == 0) {
        threadParams.stackSize = size;
        threadParams.entry = func_003C5270;
        threadParams.stack = stack;
        threadParams.gp = NULL;
        threadParams.priority = priority;
        threadParams.name = threadName;
        callbackThread = createThread(&threadParams);
        StartThread(callbackThread, NULL);
    } else {
        changePriority(callbackThread, priority);
        created = 0;
    }
    return created;
}
