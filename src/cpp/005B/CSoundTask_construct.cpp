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
extern char CSoundTask_vtable[];
extern u8 D_006B3F10;
extern s32 D_00697D74;
extern s32 D_00697D78;
extern s32 D_00697D60;
extern char D_00697D80[];
extern char D_00742CD0[];
extern char D_00734070[];
s32 SHandle_none(void) throw();
void CTask_construct_base(void *self, s32 a) throw();
s32 soundThread_onVblankEnd(s32) throw();
void soundThread_run(void *) throw();
s32 AddIntcHandler(s32, s32 (*)(s32), s32) throw();
s32 CreateThread(ThreadParam *) throw();
s32 StartThread(s32, void *) throw();
s32 ChangeThreadPriority(s32, s32) throw();
s32 sound_initLibraries(void) throw();
s32 sound_reserveSpuAreas(void) throw();
s32 sceSpu2MemInit(void *, s32, s32) throw();
}

struct Obj {
    void *vt;
    s32 pad[4];
    s32 x14;
    s32 x18;
};

/* Makes the top task of the sound system; the first time it also starts the sound thread, the libraries and the areas
 * of the sound memory. */
extern "C" void CSoundTask_construct(Obj *self)
{
    CTask_construct_base(self, SHandle_none());
    self->vt = CSoundTask_vtable;
    self->x14 = 0;
    self->x18 = 0;
    if (!D_006B3F10) {
        ThreadParam tp;
        D_006B3F10 = 1;
        D_00697D78 = AddIntcHandler(3, soundThread_onVblankEnd, 0);
        tp.entry = (void *)soundThread_run;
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
        sound_initLibraries();
        sound_reserveSpuAreas();
        sceSpu2MemInit(D_00697D80, 0x20, 0);
    }
    SoundBgm::reserveAllocForCostume();
}
