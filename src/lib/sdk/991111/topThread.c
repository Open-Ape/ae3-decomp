// topThread (libkernl, EE kernel thread helper): waits on the semaphore at D_00769B90, pops a {cmd, arg} entry
// from a 512-entry ring and dispatches it; unknown commands print the message at D_0072B308.
// Built with ee-gcc 2.9-ee-991111 -O2 -G0: fills jal delay slots and saves registers in 16-byte slots
// (2.96 gives 8-byte slots and jal;nop, 3.2 allocates from t7 down).
#include "common.h"

typedef struct {
    u8 cmd;
    u8 arg;
} TopEnt;

typedef struct {
    s32 readIndex;
    s32 writeIndex;
    TopEnt ent[512];
} TopQueue;

extern s32 D_00769B90;
s32 WaitSema(s32 sema);
s32 WakeupThread(s32 a);
s32 RotateThreadReadyQueue(s32 a);
s32 SuspendThread(s32 a);
extern char D_0072B308[];
void kprintf(const char *fmt, ...);

void topThread(TopQueue *q)
{
    s32 idx;

    while (1) {
        WaitSema(D_00769B90);
        idx = q->readIndex & 0x1FF;
        q->readIndex = idx + 1;
        switch (q->ent[idx].cmd) {
        case 0:
            WakeupThread(q->ent[idx].arg);
            break;
        case 1:
            RotateThreadReadyQueue(q->ent[idx].arg);
            break;
        case 2:
            SuspendThread(q->ent[idx].arg);
            break;
        default:
            kprintf(D_0072B308);
            break;
        }
    }
}

extern TopQueue requests __asm__("D_00769B98");
extern s32 helperThread __asm__("D_006A1788");
s32 iSignalSema(s32 semaphore);
s32 _iWakeupThread(s32 thread);
s32 _iSuspendThread(s32 thread);

static inline int interruptThreadId(void)
{
    register int id __asm__("$2");
    __asm__ volatile("li $3,-47\n\tsyscall" : "=r"(id) : : "$3");
    return id;
}

static inline s32 enqueueRequest(s32 command, s32 argument)
{
    s32 index = requests.writeIndex & 511;
    requests.writeIndex = index + 1;
    requests.ent[index].cmd = command;
    requests.ent[index].arg = argument;
    iSignalSema(D_00769B90);
    return argument;
}

s32 iWakeupThread(s32 thread)
{
    s32 current = interruptThreadId();
    if (current != thread)
        return _iWakeupThread(thread);
    if ((u32)current >= 256 || !helperThread)
        return -1;
    return enqueueRequest(0, current);
}

s32 iRotateThreadReadyQueue(s32 priority)
{
    if ((u32)priority >= 128 || !helperThread)
        return -1;
    return enqueueRequest(1, priority);
}

s32 iSuspendThread(s32 thread)
{
    s32 current = interruptThreadId();
    if (current != thread)
        return _iSuspendThread(thread);
    if ((u32)current >= 256 || !helperThread)
        return -1;
    return enqueueRequest(2, current);
}
