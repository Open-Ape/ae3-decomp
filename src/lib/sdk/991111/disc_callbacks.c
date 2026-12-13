#include "common.h"
typedef void (*DiscHandler)(int cause);
typedef void (*PowerHandler)(void *argument);

int sceCdSync(int mode);
int DIntr(void);
int enableInterrupts(void) __asm__("func_0043FBF0");
int PowerOffCB(void);
extern volatile DiscHandler discHandler __asm__("D_00745F80");
extern void * volatile discGp __asm__("D_00745F84");
extern volatile PowerHandler powerHandler __asm__("D_00745F88");
extern void * volatile powerGp __asm__("D_00745F8C");
extern void * volatile powerArg __asm__("D_00745F90");
extern volatile int powerState __asm__("D_0069A548");

DiscHandler sceCdCallback(DiscHandler callback)
{
    register void *gp __asm__("$28");
    DiscHandler previous;
    int enabled;
    if (sceCdSync(1))
        return NULL;
    enabled = DIntr();
    previous = discHandler;
    discHandler = callback;
    discGp = gp;
    if (enabled)
        enableInterrupts();
    return previous;
}

PowerHandler sceCdPOffCallback(PowerHandler callback, void *argument)
{
    PowerHandler previous;
    int enabled;
    if (powerState < 0)
        PowerOffCB();
    enabled = DIntr();
    previous = powerHandler;
    powerArg = argument;
    powerHandler = callback;
    __asm__ volatile("sw $gp,%0" : "=m"(powerGp));
    if (enabled)
        enableInterrupts();
    return previous;
}
