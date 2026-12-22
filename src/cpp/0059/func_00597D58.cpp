#include "common.h"

/* Layouts inferred from the clip calls and the state updates; they follow the other actions of this area. */
struct Params { f32 start, end, rate; };
struct Clip { s128 text[2]; Params params; };
struct Track { u8 pad[0x40]; s32 active; };
struct Node { u8 pad[0x140]; Track *track; };
struct Actor {
    u8 pad[0x48C];
    s32 flags;
    u8 pad490[0x8B8 - 0x490];
    s32 pose;
};
struct Trail { u8 pad[0xD8]; f32 time, length; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0x20];
    s32 kind;
    u8 pad48[0x50];
    bool shown;
    f32 size;
    u8 padA0[0x14];
    s32 effect;
    u8 mode;
    u8 padB9[0x3F];
    f32 speed;
    u8 padFC[4];
    f32 side;
    u8 pad104[0x14];
    s32 step;
    u8 pad11C[0x10];
    f32 begin, start, end;
    s32 type;
    f32 range;
    u8 pad140[0x28];
    u8 armed;
    s32 last, phase, state, index;
    f32 time, rate;
    s32 delay, period;
    u8 pad18C[4];
    s32 hits;
};

extern "C" {
void func_0031ADC4(Params *, f32, f32);
void func_0031AE0C(Params *, f32, f32, f32);
Node *func_0031AF8C(void *, Clip *, s32, f32);
void *func_00344DA0(Actor *);
void func_00350F54(Clip *, const char *, Params *);
void func_00350FA8(Clip *, const char *);
s32 func_0036F508(void *, s32, s32);
extern f32 D_00635484;
extern Trail *D_006971D8;
extern u8 D_00698E48[];
extern const char D_0070E2A8[], D_0070E2B8[];
}

/* A negative end repeats the start. */
static inline void setRange(Action *self, f32 start, f32 end)
{
    /* matching device: restricted pointers make the two stores independent, so the end can be stored first. */
    f32 *__restrict__ first = &self->start;
    f32 *__restrict__ last = &self->end;
    *first = start;
    *last = end < 0.0f ? start : end;
}

/* matching device: a store through a restricted pointer is independent of the other fields of its type. */
template <class T>
static inline void put(T &field, T value)
{
    T *__restrict__ target = &field;
    *target = value;
}

/* Prepares the swing of an attack: clears it on a finished or sideways step, otherwise starts its clip and sets the
 * frames in which it hits. */
extern "C" void func_00597D58(Action *self)
{
    Clip special, simple;
    Params params;
    Clip first, second;
    Actor *actor = self->actor;
    D_006971D8->time = D_006971D8->length = 0.0f;
    if (self->state == 1 || self->side != 0.0f) {
        self->shown = false;
        actor->flags &= ~0xA0;
        self->time = 0.0f;
        self->rate = 0.0f;
        self->last = -1;
        self->phase = 0;
        self->index = 0;
        self->hits = 0;
        put(self->state, 2);
        self->delay = (s32)(D_00635484 * 6.4999986f * 0.016666666f);
        self->period = (s32)(D_00635484 * 8.4999981f * 0.016666666f);
        setRange(self, -1.0f, -1.0f);
        put(self->begin, -1.0f);
        self->size = 0.0f;
        put(actor->pose, 0);
    } else if (self->kind == 1) {
        func_00350FA8(&special, D_0070E2B8);
        func_0031AF8C(func_00344DA0(actor), &special, 0, 1.0f)->track->active = 1;
        actor->pose = 3;
        setRange(self, 16.0f, -1.0f);
        self->mode = 2;
        self->type = 7;
        self->begin = -1.0f;
        self->range = 3.0f;
    } else {
        const char *key = D_0070E2A8;
        if (!self->step) {
            func_0031ADC4(&params, 1.0f, 3.0f);
            func_00350F54(&simple, key, &params);
            /* matching device: keeps the arguments of the call above in order. */
            asm("");
            func_0031AF8C(func_00344DA0(actor), &simple, 4, 1.0f)->track->active = 1;
        } else {
            s32 frames = func_0036F508(D_00698E48, 0, 4) + 4;
            func_0031AE0C(&params, 1.0f, 3.0f, 5.0f);
            func_00350F54(&first, key, &params);
            func_0031ADC4(&params, 1.0f, 6.0f);
            func_00350F54(&second, key, &params);
            Node *node = func_0031AF8C(func_00344DA0(actor), &first, frames, 0.35f);
            node->track->active = 1;
            func_0031AF8C(node, &second, frames, 1.0f)->track->active = 1;
        }
        self->armed = 0;
        self->effect = 49;
        put(self->speed, 22.0f);
        setRange(self, 29.0f, 20.0f);
        self->type = 1;
        put(self->begin, 9.0f);
    }
}
