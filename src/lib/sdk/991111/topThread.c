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
s32 func_00435B20(s32 sema);
s32 func_00435A10(s32 a);
s32 func_00435990(s32 a);
s32 func_00435A50(s32 a);
extern char D_0072B308[];
s32 func_00438848(const char *fmt, ...);

void topThread(TopQueue *q)
{
    s32 idx;

    while (1) {
        func_00435B20(D_00769B90);
        idx = q->readIndex & 0x1FF;
        q->readIndex = idx + 1;
        switch (q->ent[idx].cmd) {
        case 0:
            func_00435A10(q->ent[idx].arg);
            break;
        case 1:
            func_00435990(q->ent[idx].arg);
            break;
        case 2:
            func_00435A50(q->ent[idx].arg);
            break;
        default:
            func_00438848(D_0072B308);
            break;
        }
    }
}

extern TopQueue requests __asm__("D_00769B98");
extern s32 helperThread __asm__("D_006A1788");
s32 func_00435B10(s32 semaphore);
s32 func_00435A20(s32 thread);
s32 func_00435A60(s32 thread);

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
    func_00435B10(D_00769B90);
    return argument;
}

s32 iWakeupThread(s32 thread)
{
    s32 current = interruptThreadId();
    if (current != thread)
        return func_00435A20(thread);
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
        return func_00435A60(thread);
    if ((u32)current >= 256 || !helperThread)
        return -1;
    return enqueueRequest(2, current);
}
