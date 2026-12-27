// One step of a menu flow, called every frame with the flow's step counter. Even steps wait for the current
// sub-screen to finish (TaskList_update) and pick the next step from its result; odd steps create the next sub-screen
// and hand it the pieces of this object it works on. Step 15 ends the flow.
//
// The step counter has three accessors: Task_getStep reads it, Task_setStep jumps to a step and Task_nextStep
// moves on to the next one. A jump also deletes the finished sub-screen (Leave), so every branch that picks a step
// makes its own call; the compiler merges their common tail.
// The sub-screens are built with the allocator operator_new and their constructor; the setters take their
// arguments in the order retail evaluates them.
#include "common.h"

typedef unsigned int size_t;

struct Step;
struct Out;

struct Sub {
    virtual ~Sub();
};

struct Pair {
    s32 a;
    s32 b;
};

struct SubA : Sub {
    u8 pad4[0x8D0 - 4];
    s32 f8D0;
    u8 pad8D4[0x8E0 - 0x8D4];
    u8 f8E0[0x9A0 - 0x8E0];
    void *f9A0;
    s32 f9A4;
};

struct SubB : Sub {
    u8 pad4[0x1C30 - 4];
    s32 *f1C30;
    s32 f1C34;
    void *f1C38;
    void Set(void *b, s32 *a) { f1C30 = a; f1C38 = b; }
};

struct SubC : Sub {
    u8 pad4[0x7B4 - 4];
    s32 f7B4;
    s32 *f7B8;
    void *f7BC;
};

struct SubD : Sub {
    u8 pad4[0x16F4 - 4];
    s32 f16F4;
    void *f16F8;
};

struct SubE : Sub {
    u8 pad4[0x788 - 4];
    void *f788;
    void *f78C;
    void Set(void *b, void *a) { f78C = a; f788 = b; }
};

struct SubF : Sub {
    u8 pad4[0x79C - 4];
    s32 f79C;
    s32 f7A0;
    s32 *f7A4;
    void *f7A8;
    void Set(s32 b, s32 *c, s32 d, void *a) { f7A8 = a; f79C = b; f7A4 = c; f7A0 = d; }
};

struct Obj {
    u8 pad0[0x238];
    Pair f238;
    u8 f240[0x274 - 0x240];
    s32 f274;
    s16 f278;
    s16 f27A;
    s16 f27C;
    s16 f27E;
    Sub *f280;
    s32 f284;
    s32 f288;
    u8 pad28C[4];
    u8 f290[0x2E0 - 0x290];
    s32 f2E0;
};

extern "C" {
void *operator_new(size_t);
u32 Task_getStep(Step *);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
s32 TaskList_update(Sub *);
void MenuMusic_update(void *);
void TaskList_deleteAll(Obj *);
void screenFade_toBlack(f32);
#ifdef VERSION_SCPS_15096
void screenFade_fromBlack(f32);
#endif
void ApeThrowRanking_clearNewMarks(void *);
void TextMenu_setPlaceTo(void *, Pair *);
Pair *CursorGrid_getPlace(void *);
void ApeThrowTitle_construct(void *);
void ApeThrowSelect_construct(void *);
void ApeThrowVs_construct(void *);
void ApeThrowGame_construct(void *);
void ApeThrowGame_start(SubD *, s32 *, s32, void *);
void ApeThrowRecord_construct(void *);
void ApeThrowWinner_construct(void *);
void ApeThrowInst_construct(void *);
void ApeThrow_run(Obj *self, Step *step);
}

static inline s32 Mode(Obj *self)
{
    if (self->f238.b != 0) {
        return 2;
    }
    return 1;
}

static inline void Leave(Obj *self, Step *step, s32 next)
{
    Task_setStep(step, next);
    delete self->f280;
    self->f280 = 0;
}

void ApeThrow_run(Obj *self, Step *step)
{

    switch (Task_getStep(step)) {
    case 0:
        self->f274 = 0;
        self->f278 = 0;
        self->f27A = 0;
        self->f27C = 1;
        self->f27E = 1;
        self->f238.a = 0;
        self->f238.b = 0;
        self->f2E0 = 0;
        screenFade_toBlack(0.0f);
        Task_nextStep(step);
        break;
    case 1: {
        ApeThrowRanking_clearNewMarks(self->f240);
        SubA *p = (SubA *)operator_new(0x9B0);
        ApeThrowTitle_construct(p);
        p->f9A0 = self->f290;
        p->f9A4 = self->f2E0;
        self->f280 = p;
        TextMenu_setPlaceTo(p->f8E0, &self->f238);
        Task_nextStep(step);
        break;
    }
    case 2:
        if (!TaskList_update(self->f280)) {
            SubA *p = (SubA *)self->f280;
            self->f238 = *CursorGrid_getPlace(p->f8E0);
            self->f2E0 = 1;
            if (p->f8D0 != 0) {
                if (self->f238.b < 2) {
                    self->f274 = self->f238.b + 1;
                    Leave(self, step, 3);
                } else if (self->f238.b == 2) {
                    Leave(self, step, 13);
                } else {
                    Leave(self, step, 15);
                }
            } else {
                Leave(self, step, 15);
            }
        }
        break;
    case 3: {
        SubB *p = (SubB *)operator_new(0x1C40);
        ApeThrowSelect_construct(p);
        p->Set(self->f290, &self->f274);
        self->f280 = p;
        Task_nextStep(step);
        break;
    }
    case 4:
        if (!TaskList_update(self->f280)) {
            if (((SubB *)self->f280)->f1C34 != 0) {
                if (self->f274 == 2) {
                    Leave(self, step, 5);
                } else {
                    Leave(self, step, 7);
                }
            } else {
                Leave(self, step, 1);
            }
        }
        break;
    case 5: {
        SubC *p = (SubC *)operator_new(0x7C0);
        ApeThrowVs_construct(p);
        p->f7B8 = &self->f274;
        p->f7BC = self->f290;
        p->f7B4 = self->f284;
        self->f280 = p;
        Task_nextStep(step);
        break;
    }
    case 6:
        if (!TaskList_update(self->f280)) {
            delete self->f280;
            self->f280 = 0;
            Task_setStep(step, 7);
        }
        break;
    case 7: {
        SubD *p = (SubD *)operator_new(0x18D0);
        ApeThrowGame_construct(p);
        self->f280 = p;
        if (self->f238.b == 0) { self->f274 = 1; } else { self->f274 = 2; }
        p->f16F8 = self->f290;
        ApeThrowGame_start(p, &self->f274, self->f284, self->f240);
        Task_nextStep(step);
        break;
    }
    case 8:
        if (!TaskList_update(self->f280)) {
            self->f288 = ((SubD *)self->f280)->f16F4;
            if (self->f238.b == 0) {
                Leave(self, step, 9);
            } else if (self->f288 == -1) {
                self->f2E0 = 1;
                Leave(self, step, 9);
            } else {
                Leave(self, step, 11);
            }
        }
        break;
    case 9: {
        SubE *p = (SubE *)operator_new(0x7A0);
        ApeThrowRecord_construct(p);
        p->Set(self->f240, self->f290);
        self->f280 = p;
        Task_nextStep(step);
        break;
    }
    case 10:
        if (!TaskList_update(self->f280)) {
            self->f2E0 = 0;
            Leave(self, step, 1);
        }
        break;
    case 11: {
        SubF *p = (SubF *)operator_new(0x7B0);
        ApeThrowWinner_construct(p);
        p->Set(self->f284, &self->f274, self->f288, self->f290);
        self->f280 = p;
        Task_nextStep(step);
        break;
    }
    case 12:
        if (!TaskList_update(self->f280)) {
            delete self->f280;
            self->f280 = 0;
            self->f2E0 = 0;
            Task_setStep(step, 9);
        }
        break;
    case 13: {
        Sub *p = (Sub *)operator_new(0x770);
        ApeThrowInst_construct(p);
        self->f280 = p;
        Task_nextStep(step);
        break;
    }
    case 14:
        if (!TaskList_update(self->f280)) {
            Leave(self, step, 1);
        }
        break;
    case 15:
#ifdef VERSION_SCPS_15096
        screenFade_fromBlack(0.0f);
#endif
        TaskList_deleteAll(self);
        break;
    }
    MenuMusic_update(self->f290);
}
