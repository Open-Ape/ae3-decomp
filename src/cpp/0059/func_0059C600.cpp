#include "common.h"

namespace {
/* Offsets inferred from the accesses below. */
typedef f32 (*Curve)(f32);
struct Group { u8 pad[0x18]; s32 kind; };
struct Actor {
    u8 pad[0x40C];
    Group *group;
    u8 pad410[0x60];
    s32 traits;
    u8 pad474[0x83C - 0x474];
    f32 reach;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0x6C];
    const char *effect;
    u8 pad94[4];
    bool shown;
    u8 pad99[3];
    f32 size, fade, alpha;
    u8 padA8[0x18];
    s128 direction;
    u8 padD0[0x30];
    f32 side;
    u8 pad104[0x14];
    s32 step;
    u8 pad11C[4];
    s128 *target;
    u8 pad124[0xC];
    f32 start, end;
    s32 mode;
    f32 range;
    u8 pad140[4];
    f32 width, height;
    s32 count;
    s128 *source;
    u8 pad154[0x14];
    s32 kind;
    u8 armed;
    u8 pad16D[3];
    s32 slot;
};
struct Sight {
    s128 offset;
    s128 direction;
    s32 kind;
    f32 range, angle, height;
    Sight(s128 o, const s128 &d, s32 k, f32 r, f32 a, f32 h)
    {
        kind = k;
        range = r;
        angle = a;
        height = h;
        offset = o;
        direction = d;
    }
};
}

extern "C" {
extern f32 D_00635484;
extern u8 *D_00697208;
extern const char D_0070EB20[];
f32 func_0057F644(f32);
void *func_00336254(Actor *, const Sight &, s32, s32, s32, s32, s32);
void func_00351324(Action *, void *);
void func_003452F8(Actor *, s128, Curve, f32, f32);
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

/* Aims the attack of the current step and sets up its trail effect; the first step also launches the actor. */
extern "C" void func_0059C600(Action *self)
{
    Actor *actor = self->actor;
    u8 armed = self->armed;
    s32 step = self->step;
    s32 first = step == 0;
    if (first || armed || !self->kind)
        actor->reach = 9999.0f;
    s128 direction = self->direction;
    s32 fresh = !armed;
    f32 range = actor->traits & 0x80 ? 30.0f : 25.0f;
    s32 kind, type;
    if (step == 0) {
        kind = self->kind;
        type = 2;
    } else if (step % 2 == 0) {
        type = 2;
        kind = 2;
    } else {
        type = 8;
        if (!(self->side > 0.0f))
            type = 10;
        kind = 6;
    }
    func_00351324(self, func_00336254(actor, Sight(0, direction, 8, range, 0.785398066f, 15.0f), fresh, type,
                                      (s32)(D_00635484 * 6.49999857f * 0.0166666657f), self->slot + step, kind));
    if ((u32)(actor->group->kind - 2) < 2 && (armed || first)) {
        setRange(self, 18.0f, -1.0f);
        self->mode = 4;
        self->range = 12.0f;
        self->width = 10.0f;
        self->height = 13.0f;
        self->count = 0;
        self->source = (s128 *)(D_00697208 + 0xC0);
        self->target = (s128 *)(D_00697208 + 0xD0);
        self->effect = D_0070EB20;
        self->shown = false;
        self->size = 4.0f;
        self->fade = -1.0f;
        self->alpha = 1.0f;
    } else {
        setRange(self, -1.0f, -1.0f);
        self->mode = 0;
        self->shown = false;
        /* matching device: the width is independent of the other stores in the same way. */
        f32 *__restrict__ width = &self->width;
        self->range = -1.0f;
        *width = -1.0f;
        self->size = 4.0f;
    }
    if (!armed)
        func_003452F8(actor, self->direction, func_0057F644, 9.4f, 0.25f);
    self->armed = 0;
}
