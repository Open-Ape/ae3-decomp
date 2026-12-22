#include "common.h"

struct Name { s128 text; };
struct Handler { void *fn; void *delta; };
struct Actor;
struct Params { s32 x, y, frames, value, scale; };

struct Action {
    const char *vtable;
    Name name;
    Actor *actor;
    void *result;
    u8 done, failed, hit;
};
struct Beam {
    u8 pad[0x40];
    void *handle;
    s16 f44, f46;
    u8 active;
    f32 width, y, rate;
};
struct ClubAction : Action {
    Handler handler;
    s32 x, y, frames, value, scale;
    u8 pad48[8];
    Beam beam;
    u8 padA8[8];
    s32 delay;
};

extern "C" {
extern const Name D_0070E240;
extern const Handler D_0070E250;
extern const char D_006B2BA8[];
extern f32 D_00635484;
void func_00597C70(Beam *);
void *func_00349604();

void func_00597714(ClubAction *self, Actor *actor, Params *params)
{
    self->done = 0;
    self->failed = 0;
    self->hit = 0;
    s128 text = D_0070E240.text;
    void *fn = D_0070E250.fn, *delta = D_0070E250.delta;
    self->result = 0;
    self->x = params->x;
    self->y = params->y;
    self->frames = params->frames;
    self->value = params->value;
    self->scale = params->scale;
    self->name.text = text;
    self->actor = actor;
    self->vtable = D_006B2BA8;
    self->handler.fn = fn;
    self->handler.delta = delta;
    func_00597C70(&self->beam);
    self->delay = (s32)(D_00635484 * 1.4999989f * 0.016666666f);
    self->beam.handle = func_00349604();
    self->beam.width = *(f32 *)&params->x;
    self->beam.y = -1.0f;
    self->beam.active = 0;
    self->beam.rate = 0.1f;
}
}
