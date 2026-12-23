#include "common.h"

typedef struct {
    s32 status;
    void *entry;
    void *stack;
    s32 stackSize;
    void *gpReg;
    s32 initPriority;
    s32 currentPriority;
    u32 attr;
    u32 option;
    s32 waitType;
    s32 waitId;
    s32 wakeupCount;
} ThreadParam;

extern char D_006EE118[];
extern void *D_0064ADF0;
extern u8 D_00649DF0[];
extern s32 D_00649DE0;
extern s8 D_00734070;

void scePrintf(const char *s, ...);
void *func_0041B800(s32 size);
void func_0051E720(void *p, s32 a, s32 b, s32 c, s32 d);
void func_00284268(void *arg);
s32 func_002843D4(s32 cause);
s32 CreateThread(ThreadParam *tp);
s32 StartThread(s32 id, void *arg);
s32 AddIntcHandler(s32 cause, s32 (*handler)(s32), s32 next);
s32 EnableIntc(s32 cause);

void func_00284474(void)
{
    ThreadParam tp;
    void *p;

    scePrintf(D_006EE118);
    p = func_0041B800(0x218);
    func_0051E720(p, 0x100, 0xE0, 0x800, 0x800);
    D_0064ADF0 = p;
    tp.entry = func_00284268;
    tp.stack = D_00649DF0;
    tp.stackSize = 0x1000;
    tp.initPriority = 2;
    tp.gpReg = &D_00734070;
    D_00649DE0 = CreateThread(&tp);
    StartThread(D_00649DE0, 0);
    AddIntcHandler(5, func_002843D4, 0);
    EnableIntc(5);
}
