/* matching device: -mno-check-zero-division omits the divide trap, as in the game. */
/* Advances the animation blend of a model: fade out, hold and fade in, then the next queued motion. */
#include "common.h"

struct Animator;
struct Model {
    u8 pad[0xFC];
    Animator *animator;
};
struct Motion {
    const char *name, *path, *next;
    u8 looped, pad[3];
};

/* Partial layout inferred from the blend update and its neighbours. */
struct Animated {
    u8 pad00[0x1C];
    Model *model;
    u8 pad20[0xF0 - 0x20];
    u8 looped;
    u8 padF1[7];
    f32 rate;
    s32 clip;
    f32 time;
    s32 nextClip;
    f32 nextTime;
    u8 pad10C[0x118 - 0x10C];
    f32 fadeRate;
    u8 pad11C;
    bool paused;
    u8 pad11E[0x1C4 - 0x11E];
    bool finished;
    s32 phase;
    u8 pad1CC[4];
    f32 weight;
    Motion *motions;
    s32 count, current;
    s32 frame;
};

extern "C" {
extern f32 D_00635488;
extern const char D_006BA3E0[];
s32 strcmp(const char *, const char *);
void func_0010EFE0(Animated *, const char *);
const char *func_0010EFB8(Animated *, s32);
void func_0010F00C(Animated *, s32);
void func_0023C1D8(Animator *, s32);
void func_0023C41C(Animator *, s32, s32, f32);
void func_0023C860(Animator *, s32, f32);
void func_0023C87C(Animator *, s32, f32);
void func_0023C898(Animator *, f32);
s32 func_0023C8D0(Animator *, u8, f32, s32);
s32 func_0023CAA4(Animator *, s32);
f32 func_0023CAC8(Animator *, s32);
f32 func_0023CAD8(Animator *, s32);
void func_002782E0(Animated *);

void func_0010E974(Animated *self)
{
    self->finished = false;
    if (self->paused)
        return;
    if (self->phase == 0) {
        func_002782E0(self);
    } else {
        Animator *animator = self->model->animator;
        f32 blend = func_0023CAD8(animator, 2);
        f32 step = D_00635488 * self->rate;
        switch (self->phase) {
        case 0:
            break;
        case 1: {
            s32 ended = func_0023C8D0(animator, self->looped, step, 0);
            func_0023C8D0(animator, self->looped, step, 1);
            if (ended)
                self->finished = true;
            f32 floor = 0.0f;
            func_0023C860(animator, 1, self->weight);
            blend -= __builtin_fabsf(self->fadeRate * self->rate);
            if (blend < floor) {
                blend = floor;
                f32 time0 = func_0023CAC8(animator, 0);
                f32 time1 = func_0023CAC8(animator, 1);
                /* matching device: a barrier lets the clip index precede the animator argument. */
                asm("" : "+f"(time1));
                s32 clip0 = func_0023CAA4(animator, 0);
                func_0023C41C(animator, clip0, func_0023CAA4(animator, 1), blend);
                func_0023C87C(animator, 0, time0);
                func_0023C87C(animator, 1, time1);
                func_0023C860(animator, 1, self->weight);
                self->phase = 2;
            }
            func_0023C860(animator, 2, blend);
            break;
        }
        case 2: {
            func_0023C860(animator, 2, 0.0f);
            s32 ended = func_0023C8D0(animator, self->looped, step, 1);
            func_0023C8D0(animator, self->looped, step, 0);
            if (ended)
                self->finished = true;
            func_0023C860(animator, 1, self->weight);
            break;
        }
        case 3:
            if (func_0023C8D0(animator, self->looped, step, 2))
                self->finished = true;
            func_0023C860(animator, 1, self->weight);
            blend += __builtin_fabsf(self->fadeRate * self->rate);
            func_0023C860(animator, 2, blend);
            if (blend > 1.0f) {
                s32 clip = func_0023CAA4(animator, 2);
                f32 time = func_0023CAC8(animator, 2);
                func_0023C1D8(animator, clip);
                func_0023C898(animator, time);
                self->phase = 0;
                self->nextClip = self->clip = clip;
                self->nextTime = self->time = time;
            }
            break;
        }
    }
    if (self->finished) {
        self->frame = func_0023CAA4(self->model->animator, 0);
        const char *next = func_0010EFB8(self, self->current);
        if (next) {
            if (strcmp(next, D_006BA3E0) == 0)
                func_0010F00C(self, (self->current + 1) % self->count);
            else
                func_0010EFE0(self, next);
        }
    }
}
}
