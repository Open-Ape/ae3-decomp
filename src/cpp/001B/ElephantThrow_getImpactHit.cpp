#include "common.h"

/* Inferred from the five quadwords filled here and copied to the caller's record. */
struct Record {
    u128 position;
    u128 velocity;
    f32 time;
    s128 name;
    u64 serial;
};

struct Effect;
struct EffectMethods {
    u8 pad[0x10];
    s32 (*start)(Effect *, s32, s32, s32);
};
struct Effect { EffectMethods *methods; };

struct Target {
    u8 pad[0x50];
    u128 position;
};

struct Owner {
    u8 pad[0x38];
    Target *target;
    u8 pad3C[0x688 - 0x3C];
    Effect *effect;
};

struct Self {
    u8 pad[4];
    Owner *owner;
    bool active;
    u8 pad9[7];
    Record record;
};

extern "C" {
/* matching device: weak linkage keeps the serial update in one register. The original binding is unknown. */
extern __attribute__((weak)) u64 D_006A2F28;
extern const s128 D_006D5C80;
s32 cameras_shake(f32, f32, f32, f32);
}

/* On the first call after activation, records the event, starts the owner's effect and shakes the camera. */
extern "C" Record *ElephantThrow_getImpactHit(Self *self, f32 time)
{
    if (self->active) {
        Record event;
        event.time = time;
        self->active = false;
        Owner *owner = self->owner;
        event.position = owner->target->position;
        s64 serial = D_006A2F28++;
        event.serial = serial;
        event.name = D_006D5C80;
        event.velocity = 0;
        self->record = event;
        owner->effect->methods->start(owner->effect, 0, 0, 0);
        cameras_shake(2.0f, 20.0f, 1.0f, 0.0f);
    }
    return &self->record;
}
