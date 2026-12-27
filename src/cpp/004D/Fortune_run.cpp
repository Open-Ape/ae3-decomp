#include "common.h"

struct Step {
    virtual ~Step();
};
struct Pair {
    s32 a, b;
};
struct Scene {
    virtual ~Scene();
};
struct MenuA {
    u8 pad0[0x238];
    s32 f238;
    u8 pad23C[0x80C - 0x23C];
    s32 f80C;
    void *f810;
    u8 menu[0x10];
    s32 f824;
    u8 pad828[8];
    void *f830;
};
struct MenuB {
    u8 pad0[0x12B4];
    void *f12B4;
    s32 f12B8;
    void *f12BC;
    u8 pad12C0[0x20];
    void *f12E0;
};
struct MenuC {
    u8 pad0[0x748];
    void *f748;
    void *f74C;
    s32 f750;
};
struct Obj {
    u8 pad0[0x238];
    Scene *f238;
    s32 f23C;
    s32 f240;
    u8 f244[8];
    u8 f24C[0x2C0 - 0x24C];
    u8 f2C0[0x50];
    u8 f310[4];
};
extern "C" {
s32 Task_getStep(Step *);
void Task_nextStep(Step *);
void Task_setStep(Step *, s32);
void TaskList_deleteAll(Obj *);
s32 TaskList_update(Scene *);
void MenuMusic_update(void *);
Pair *CursorGrid_getPlace(void *);
void CursorGrid_setPlaceTo(void *, void *);
void screenFade_fromBlack(f32);
void FortuneTitle_construct(void *);
void FortuneToday_construct(void *);
void Fortune12Signs_construct(void *);
void FortuneSynastry_construct(void *);
void Fortune_run(Obj *, Step *);
}

/* Main sequence of the fortune telling: shows the title, opens the chosen kind of fortune, returns to the title and
 * ends when the player leaves. */
void Fortune_run(Obj *self, Step *step)
{
    switch (Task_getStep(step)) {
    case 0:
        self->f240 = -1;
        Task_nextStep(step);
        break;
    case 1: {
        MenuA *m = (MenuA *)operator new(0x860);
        FortuneTitle_construct(m);
        m->f810 = self->f310;
        m->f80C = self->f23C;
        m->f830 = self->f2C0;
        self->f238 = (Scene *)m;
        CursorGrid_setPlaceTo(m->menu, self->f244);
        m->f238 = self->f240;
        Task_nextStep(step);
        break;
    }
    case 2:
        if (TaskList_update(self->f238) == 0) {
            MenuA *m = (MenuA *)self->f238;
            Pair *pr = CursorGrid_getPlace(m->menu);
            ((s32 *)self->f244)[0] = pr->a;
            ((s32 *)self->f244)[1] = pr->b;
            self->f240 = m->f824;
            if (m->f238) {
                Task_setStep(step, 0);
                if (self->f240 == 0)
                    Task_setStep(step, 3);
                else if (self->f240 == 1)
                    Task_setStep(step, 5);
                else
                    Task_setStep(step, 7);
            } else {
                Task_setStep(step, 9);
            }
            if (self->f238)
                delete self->f238;
            self->f238 = 0;
        }
        break;
    case 3: {
        MenuB *m = (MenuB *)operator new(0x1580);
        FortuneToday_construct(m);
        void *a = self->f310; void *e = self->f2C0; void *c = self->f24C;
        m->f12BC = c;
        m->f12B4 = a;
        m->f12B8 = self->f23C;
        m->f12E0 = e;
        self->f238 = (Scene *)m;
        Task_nextStep(step);
        break;
    }
    case 4:
    case 6:
    case 8:
        if (TaskList_update(self->f238) == 0) {
            Task_setStep(step, 1);
            if (self->f238)
                delete self->f238;
            self->f238 = 0;
        }
        break;
    case 5: {
        MenuC *m = (MenuC *)operator new(0x8D0);
        Fortune12Signs_construct(m);
        m->f748 = self->f310;
        m->f74C = self->f24C;
        m->f750 = self->f23C;
        self->f238 = (Scene *)m;
        Task_nextStep(step);
        break;
    }
    case 7: {
        MenuC *m = (MenuC *)operator new(0xA60);
        FortuneSynastry_construct(m);
        void *a = self->f310;
        m->f74C = self->f24C;
        m->f748 = a;
        self->f238 = (Scene *)m;
        Task_nextStep(step);
        break;
    }
    case 9:
        screenFade_fromBlack(0.0f);
        TaskList_deleteAll(self);
        break;
    }
    MenuMusic_update(self->f2C0);
}
