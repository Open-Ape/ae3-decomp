#include "common.h"

namespace {
/* Offsets inferred from the accesses below. */
struct Actor {
    u8 pad[0x470];
    s32 traits;
    u8 pad474[0x83C - 0x474];
    f32 reach;
    s32 mode;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0x9C];
    u128 direction;
    u8 padD0[0x48];
    s32 slot;
};
struct Sight {
    u128 offset;
    u128 direction;
    s32 kind;
    f32 range, angle, height;
    Sight(u128 o, const u128 &d, s32 k, f32 r, f32 a, f32 h)
    {
        offset = o;
        direction = d;
        kind = k;
        range = r;
        angle = a;
        height = h;
    }
};
}

extern "C" {
extern f32 D_00635484;
void *func_00336254(Actor *, const Sight &, s32, s32, s32, s32, s32);
void func_00351324(Action *, void *);

/* Starts the attack that follows, with a longer range for actors that have the trait. */
void func_0059C228(Action *self)
{
    Actor *actor = self->actor;
    u128 direction = self->direction;
    actor->mode = 34;
    actor->reach = 9999.0f;
    f32 range = actor->traits & 0x80 ? 30.0f : 20.0f;
    func_00351324(self, func_00336254(actor, Sight(0, direction, 8, range, 0.785398066f, 25.0f), 1, 13,
                                      (s32)(D_00635484 * 6.49999857f * 0.0166666657f), self->slot, 4));
}
}
