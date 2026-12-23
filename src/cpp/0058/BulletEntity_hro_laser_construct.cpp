#include "common.h"

/* Layouts are inferred from the constructor's stores. */
struct Name { u128 a, b; };
struct Meter { u8 pad0[0x1A4]; f32 value; };
struct Limits { u8 pad0[0x50]; f32 step, maximum; };
struct Game { u8 pad0[0xF0]; Limits *limits; };
struct Item {
    void *vtable;
    u8 pad4[0x5C];
    Meter *meter;
    bool active;
    u8 pad65[0x1B];
    s32 owner;
    s16 kind, count, variant;
    s32 timer;
};

extern "C" {
extern const char D_0070A9A0[];
extern const Name D_0070A980;
extern char BulletEntity_hro_laser_vtable[], D_00698E48[];
extern Game *D_00697CF4;
extern f32 D_00635484;
void BulletEntity_006B3CE0_construct_base(Item *, const char *, void *, s128, s128);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
s32 func_0036F508(void *, s32, s32);
}

extern "C" void BulletEntity_hro_laser_construct(Item *self, s32 owner, void *list, s128 position, s128 direction, s32 kind, s32 count)
{
    BulletEntity_006B3CE0_construct_base(self, D_0070A9A0, list, position, direction);
    Limits *limits = D_00697CF4->limits;
    f32 maximum = limits->maximum;
    f32 steps = count;
    Name name = D_0070A980;
    Meter *meter = self->meter;
    /* matching device: empty; keeps the loads in the order maximum, value, step. */
    asm("" : "+r"(limits) : "m"(limits->step));
    f32 value = meter->value;
    self->kind = kind;
    f32 amount = limits->step;
    self->timer = 0;
    f32 gain = amount * steps;
    f32 sum = value + gain;
    f32 low;
    /* matching device: min.s as a single instruction (low = sum <? maximum). */
    asm("min.s %0,%1,%2" : "=f"(low) : "f"(sum), "f"(maximum));
    self->vtable = BulletEntity_hro_laser_vtable;
    self->count = count;
    meter->value = low;
    /* matching device: empty; these three fix the store order and the saved registers of owner, kind and count. */
    asm("" : "+m"(self->kind) : "m"(self->count), "r"(count));
    asm("" : "+r"(owner) : "m"(self->vtable), "m"(meter->value));
    self->owner = owner;
    asm("" : "+m"(self->owner) : "f"(low));

    func_0036252C(&name, position, 0x40, 0x40, 0, 0, 0, 1.0f);
    self->active = true;
    self->variant = func_0036F508(D_00698E48, 1, 5);
    self->timer = (s32)(D_00635484 * 1.499998927116394f * 0.01666666567325592f);
}
