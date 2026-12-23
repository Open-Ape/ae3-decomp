#include "common.h"

struct ThreadParam {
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
};

struct SoundBgm {
    static void reserveAllocForCostume();
};

extern "C" {
extern char D_006B3F20[];
extern u8 D_006B3F10;
extern s32 D_00697D74;
extern s32 D_00697D78;
extern s32 D_00697D60;
extern char D_00697D80[];
extern char D_00742CD0[];
extern char D_00734070[];
s32 func_003705AC(void) throw();
void func_001EF084(void *self, s32 a) throw();
s32 func_0035F4C4(s32) throw();
void func_0035F4A4(void *) throw();
s32 AddIntcHandler(s32, s32 (*)(s32), s32) throw();
s32 CreateThread(ThreadParam *) throw();
s32 StartThread(s32, void *) throw();
s32 ChangeThreadPriority(s32, s32) throw();
s32 func_0035F97C(void) throw();
s32 func_003632A4(void) throw();
s32 sceSpu2MemInit(void *, s32, s32) throw();
}

struct Obj {
    void *vt;
    s32 pad[4];
    s32 x14;
    s32 x18;
};

extern "C" void func_005B6924(Obj *self)
{
    func_001EF084(self, func_003705AC());
    self->vt = D_006B3F20;
    self->x14 = 0;
    self->x18 = 0;
    if (!D_006B3F10) {
        ThreadParam tp;
        D_006B3F10 = 1;
        D_00697D78 = AddIntcHandler(3, func_0035F4C4, 0);
        tp.entry = (void *)func_0035F4A4;
        tp.stack = D_00742CD0;
        tp.stackSize = 0x2000;
        tp.initPriority = 0x18;
        tp.gpReg = D_00734070;
        D_00697D74 = CreateThread(&tp);
        if (D_00697D74 != -1) {
            StartThread(D_00697D74, 0);
        }
        D_00697D60 = D_00697D74;
        ChangeThreadPriority(D_00697D60, 2);
        func_0035F97C();
        func_003632A4();
        sceSpu2MemInit(D_00697D80, 0x20, 0);
    }
    SoundBgm::reserveAllocForCostume();
}
