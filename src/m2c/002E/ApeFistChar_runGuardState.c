#include "common.h"

typedef struct {
    u8 pad[0x100];
    f32 f100;
} Sub;

typedef struct {
    u8 pad0[0x238];
    s32 h238;
    u8 pad23C[0x14];
    Sub *p250;
    f32 f254;
    u8 pad258[0x50];
    s32 state2A8;
    s32 pad2AC;
    s32 flag2B0;
    u8 pad2B4[0x2D30 - 0x2B4];
    u8 b2D30;
} Obj;

typedef struct { u128 a, b; } Name;

extern char D_006942F0[];
extern char D_00701C40[];
s32 Task_getStep(void *);
void Task_nextStep(void *);
void Task_setStep(void *, s32);
void ApeFistChar_startMotionOnce(Obj *, char *);
void ApeFistChar_setLampColor(Obj *, s32);
void ApeFistChar_changeState(Obj *, s32, void *);
void ApeFistChar_move(Obj *);
void ApeFistChar_updateModel(Obj *);
void Octaword_fromText(Name *, const char *);
void vibration_play(s32, Name *, f32, f32);

/* State 4: the fighter keeps its guard up while that is requested, and plays the guard motion with a vibration for
 * each hit it blocks. */
void ApeFistChar_runGuardState(Obj *self, void *arg1)
{
    s32 st;

    switch (Task_getStep(arg1)) {
    case 0:
        self->flag2B0 = 0;
        self->state2A8 = 4;
        ApeFistChar_startMotionOnce(self, D_006942F0);
        self->p250->f100 = self->f254;
        ApeFistChar_setLampColor(self, 1);
        Task_nextStep(arg1);
        break;
    case 2:
        if (self->p250->f100 == self->f254) {
            self->flag2B0 = 0;
            Task_setStep(arg1, 1);
        }
        break;
    case 1:
        if (self->flag2B0 != 0) {
            if (self->b2D30 != 0) {
                Name n;
                Octaword_fromText(&n, D_00701C40);
                vibration_play(self->h238, &n, 1.0f, 1.0f);
            }
            self->state2A8 = 4;
            self->p250->f100 = 0.0f;
            Task_nextStep(arg1);
        }
        break;
    }
    st = self->state2A8;
    if (st == 4) {
        self->state2A8 = 0;
    } else if (self->flag2B0 == 0 || !(self->p250->f100 < self->f254 * 0.5f)) {
        self->flag2B0 = 0;
        if (st != 0) {
            ApeFistChar_changeState(self, -1, arg1);
            ApeFistChar_setLampColor(self, 0);
        }
    }
    ApeFistChar_move(self);
    ApeFistChar_updateModel(self);
}
