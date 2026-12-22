#include "common.h"

struct State { u8 pad[0xD8]; s32 count; };
struct Info { u8 pad[0x10]; s32 kind; };
struct Actor {
    u8 pad00[4];
    Info *info;
    u8 pad08[0x244];
    f32 height;
    u8 pad250[0xE0];
    f32 speed;
    u8 pad334[0x9C];
    u8 sound[0x4C];
    State *state;
};
struct Self { u8 pad[0x20]; Actor *actor; u8 pad24[0x50]; s32 timer; };
struct Random;

extern "C" {
extern Random D_00698E48;
extern f32 D_00635484;
void func_00345610(Actor *, f32, f32, f32, f32);
s32 func_0033E6F4(Actor *);
s32 func_0033E9CC(Actor *);
s32 func_0033E930(Actor *, s32, f32, f32);
f32 func_0036F548(Random *, f32, f32);
void func_0034884C(void *, f32);
}

static inline void hum(Self *self)
{
    Actor *actor = self->actor;
    f32 speed = actor->speed;
    if (speed < 60.0f) {
        if (--self->timer == 0) {
            speed = 60.0f - speed;
            speed *= func_0036F548(&D_00698E48, 0.07f, 0.12f);
            /* matching device: one variable for both limits keeps them in one register. */
            f32 limit = 2.0f;
            speed = speed >? limit;
            limit = 4.0f;
            speed = speed <? limit;
            func_0034884C(actor->sound, speed);
            self->timer = (s32)(D_00635484 * 54.499996f * 0.016666666f);
        }
    }
}

extern "C" s32 func_005996F4(Self *self)
{
    Actor *actor = self->actor;
    func_00345610(actor, 0.27925265f, 1.0f, 24.0f, 0.5f);
    if (func_0033E6F4(actor))
        return func_0033E9CC(actor);
    if (actor->state->count == 0 || actor->info->kind != 7) {
        f32 height = actor->height;
        if (height >= 0.0f)
            height *= 0.5f;
        return func_0033E930(actor, 1, 0.5f, height);
    }
    hum(self);
    return 0;
}
