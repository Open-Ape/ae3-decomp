#include "common.h"

struct Step;
struct Base_001FE57C {
    u8 pad0[0xDA8];
};
struct A_001FE57C {
    u8 pad0[0x12C0 - 0xDA8];
};
struct CursorGrid {
    u8 pad0[0x1C];
};
struct FortuneDate {
    u8 pad0[0x1C];
};

extern "C" {
void TaskList_construct_base(Base_001FE57C *);
void GameLayoutSet_construct(A_001FE57C *);
void CursorGrid_construct(CursorGrid *);
void FortuneDate_construct(FortuneDate *);
extern void *FortuneToday_vtable;
}

struct Obj_001FE57C {
    void FortuneToday(Step *) __asm__("FortuneToday_run");
};
typedef void (Obj_001FE57C::*Handler)(Step *);
extern "C" void *FortuneToday_addTask(void *, const char *, Handler, s32);

struct Full_001FE57C {
    void *vt;
    u8 pad4[0xDA8 - 0x4];
    A_001FE57C fDA8;
    FortuneDate f12C0;
    s32 f12DC;
    u8 pad12E0[4];
    CursorGrid f12E4;
    CursorGrid f1300;
    s32 f131C[31];
    s32 f1398[31];
    u8 pad1414[0x1530 - 0x1414];
    FortuneDate f1530;
};

/* Prepares the menu of the fortune of the day and starts its task; called when that fortune is chosen in the title. */
extern "C" void FortuneToday_construct(Full_001FE57C *self)
{
    TaskList_construct_base((Base_001FE57C *)self);
    self->vt = &FortuneToday_vtable;
    GameLayoutSet_construct(&self->fDA8);
    FortuneDate_construct(&self->f12C0);
    self->f12DC = 0;
    CursorGrid_construct(&self->f12E4);
    CursorGrid_construct(&self->f1300);
    {
        s32 *p = self->f131C;
        s32 i = 30;
        do {
            *p = 0;
            i--;
            p++;
        } while (i != -1);
    }
    {
        s32 *p = self->f1398;
        s32 i = 30;
        do {
            *p = 0;
            i--;
            p++;
        } while (i != -1);
    }
    FortuneDate_construct(&self->f1530);
    FortuneToday_addTask(self, "FortuneToday", &Obj_001FE57C::FortuneToday, 0x10);
}
