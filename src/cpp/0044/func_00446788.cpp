// One of the per-mode steps of the object that func_00444B3C updates: step 0 resets the effects, starts the first
// motion and fades both values out over half a second, step 1 starts the second motion and marks the state as busy,
// step 2 (or mode 14) goes back to state 3.
#include "common.h"

struct Fade {
    f32 value, duration, time, rate;
    u8 pad10[4];
};
struct Effect { u8 pad[0x80]; };
struct State {
    u8 pad[0x5C];
    s32 mode, step;
    u8 pad64[8];
    f32 delay;
    u8 pad70[4];
    s32 frame;
    bool busy;
};
struct Object {
#ifndef VERSION_SCPS_15096
    u8 pad0[0x10];
#endif
    State state;
    u8 pad8C[0x64];
    void *model;
#ifdef VERSION_SCPS_15096
    u8 padF4[0xFC];
#else
    u8 padF4[0x11C];
#endif
    void *left, *right;
    u8 pad218[0x1528];
    Effect glow, spark;
    u8 pad1840[0x384];
    Fade first, second;
    u8 pad1BEC[0xF4];
    u8 trail[0x46C];
    bool f214C, f214D;
};

extern "C" {
extern const char D_006B8540[], D_006B8548[];
void func_001043E8(void *, s32, bool);
void func_00104470(void *, s32);
void func_0010A73C(void *, bool);
void func_0010A744(void *, bool);
void func_0010CD9C(Effect *);
void func_0010EFE0(void *, const char *);
void func_0044809C(Object *);
void func_00446788(Object *self);
}

static inline void play(Object *self, const char *name)
{
    func_0010EFE0(self->model, name);
    func_0010EFE0(self->left, name);
    func_0010EFE0(self->right, name);
}

void func_00446788(Object *self)
{
    self->f214C = false;
    self->f214D = false;
    s32 step = -1;
    if (!self->state.busy && !(self->state.delay > 0.0f))
        step = self->state.step;
    /* matching device: the idle step is an explicit case, which gives the retail compare order. */
    switch (step) {
    case -1:
        break;
    case 0: {
        State *state = &self->state;
        if (self->state.mode == 14) {
            func_001043E8(state, 3, true);
            break;
        }
        u8 *trail = self->trail;
        func_0010CD9C(&self->glow);
        func_0010CD9C(&self->spark);
        func_00104470(state, 1);
        play(self, D_006B8540);
        f32 half = 0.5f, zero = 0.0f;
        self->first.duration = half;
        self->state.delay = 3.0f;
        self->second.time = zero;
        self->first.time = zero;
        self->second.duration = half;
        self->first.rate = -self->first.value / half;
        self->second.rate = -self->second.value / half;
        func_0010A744(trail, true);
        func_0010A73C(trail, true);
        break;
    }
    case 1: {
        State *state = &self->state;
        play(self, D_006B8548);
        func_00104470(state, 1);
        self->state.busy = true;
        self->state.frame = 0;
        break;
    }
    case 2:
        func_001043E8(&self->state, 3, true);
        break;
    }
    func_0044809C(self);
}
