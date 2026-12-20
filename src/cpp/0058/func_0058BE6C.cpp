#include "common.h"

namespace {

/* Names inferred from the frame windows, motion updates and state transitions. */
struct Actor {
    u8 pad[0x3D0];
    u8 sound[4];
    u8 pad3D4[0x84C - 0x3D4];
    s32 active;
};
struct Owner {
    u8 pad[4];
    Actor *actor;
    u8 pad08[0x54 - 8];
    s32 count;
};
struct State {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0xC0 - 0x24];
    s128 direction;
    u8 padD0[0x168 - 0xD0];
    Owner *owner;
    u8 ready, hit, faded, moving;
    u8 pad170[8];
    f32 wave;
};
struct Motion { u8 pad[0x30]; f32 time, scale; };
struct Node { u8 pad[0x148]; Motion *motion; };
struct Handle { u8 pad[8]; Node *node; };
struct Blend {
    u8 pad[0xA0];
    s128 first, second;
    f32 distance, weight;
};

}

extern "C" {
f32 func_00344DC4(Actor *);
Handle *func_00344D90(Actor *);
void func_00349B2C(void *, const char *);
f32 func_003317FC(f32);
void func_003452F8(Actor *, s128, f32 (*)(f32), f32, f32);
f32 func_0036DA14(f32);
void func_0020C0F8(f32, f32, f32, f32);
s32 func_003439A0(Actor *, s32);
void *func_003287B4(Owner *);
void *func_00328A90(Owner *);
extern Blend *D_00697154;
extern const char D_0070B720[];

void *func_0058BE6C(State *self)
{
    Actor *actor = self->actor;
    f32 frame = func_00344DC4(actor);
    if (frame > 20.0f) {
        f32 weight = D_00697154->weight;
        D_00697154->weight = weight + (1.2f - weight) * 0.2f;
    }

    f32 scaleEnd = 19.0f;
    if (frame >= 14.0f && frame <= scaleEnd) {
        f32 t = (frame - 14.0f) / 5.0f;
        f32 scale = 1.0f - (t - t * t) * 4.0f + 0.5f;
        func_00344D90(actor)->node->motion->scale = scale;
    }
    if (frame > scaleEnd)
        func_00344D90(actor)->node->motion->scale = 1.0f;
    if ((s32)frame == 14)
        func_00349B2C(actor->sound, D_0070B720);
    if (!self->moving && frame >= 22.0f) {
        self->moving = 1;
        func_003452F8(actor, self->direction, func_003317FC, 12.0f, 0.3f);
    }

    if (frame >= 21.0f && frame <= 34.0f)
        self->wave = func_0036DA14(((frame - 21.0f) / 13.0f) * 6.2831855f) * 10.0f;
    else
        self->wave = 0.0f;
    if (frame > 28.0f && !self->faded) {
        func_0020C0F8(1.0f, -1.5f, 0.16f, 0.0f);
        self->faded = 1;
    }
    if (frame >= 29.0f && frame <= 36.0f) {
        f32 t = ((frame - 29.0f) / 7.0f) * 0.5f;
        f32 scale = 0.8f - (t - t * t) * 4.0f * 0.65f;
        func_00344D90(actor)->node->motion->scale = scale;
    }
    if (!self->ready && frame >= 31.0f)
        self->ready = 1;
    if (func_00344DC4(actor) >= 25.0f && func_003439A0(actor, 5))
        self->hit = 1;

    s32 advance = 0;
    if ((frame >= 32.0f && self->hit) || (frame >= 35.0f && func_003439A0(actor, 4)))
        advance = 1;
    void *result;
    if (advance) {
        Owner *owner = self->owner;
        s32 canUpdate = 0;
        if (owner->count >= 4)
            canUpdate = owner->actor->active == 0;
        /* matching device: test the low byte of the combined condition. */
        if (canUpdate & 0xFF)
            result = func_003287B4(owner);
        else
            result = func_00328A90(owner);
    } else {
        D_00697154->distance = 6.0f;
        D_00697154->second = 0;
        D_00697154->first = 0;
        result = NULL;
    }
    return result;
}
}
