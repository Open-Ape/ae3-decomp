#include "common.h"

/* A state name (up to 15 characters), copied as one quadword. */
struct Name { s128 text; };
/* A pointer to member as stored in .rodata: function address and adjustment. */
struct Handler { s32 fn, delta; };
struct Actor;
struct Params;
struct Model { u8 pad[0x20]; f32 scale; };

struct Action {
    const char *vtable;
    Name name;
    Actor *actor;
    s32 result;
    u8 done, failed, hit;
};
struct FlyerAction : Action {
    Handler handler;
    s32 arg;
    s32 f38, f3C, f40;
    f32 scale;
    s128 velocity;
    f32 f60;
    s32 pad64[3];
    s32 delay, period;
    s64 serial;
};

extern "C" {
extern const Name D_0070E520;
extern const Handler D_0070E530;
extern const char D_006B2D20[], D_0070E518[];
extern Params *D_00697CF4;
extern f32 D_00635484;
extern s64 D_006A2F28;
Model *func_0034AAC0(Params *, const char *);

void func_00598DF4(FlyerAction *self, Actor *actor)
{
    self->done = 0;
    self->failed = 0;
    self->hit = 0;
    s128 text = D_0070E520.text;
    s32 fn = D_0070E530.fn, delta = D_0070E530.delta;
    Params *params = D_00697CF4;
    self->actor = actor;
    self->name.text = text;
    self->vtable = D_006B2D20;
    self->handler.fn = fn;
    self->handler.delta = delta;
    self->result = 0;
    self->f38 = 0;
    self->f3C = 0;
    self->f40 = 0;
    self->scale = func_0034AAC0(params, D_0070E518)->scale;
    self->velocity = 0;
    self->f60 = 0.0f;
    self->delay = (s32)(D_00635484 * 1.4999989f * 0.016666666f);
    self->period = (s32)(D_00635484 * 10.499998f * 0.016666666f);
    s64 serial = D_006A2F28++;
    self->serial = serial;
}
}
