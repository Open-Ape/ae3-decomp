/* Shakes a pickup loose: a contact starts its fall, and full power changes its kind. */
#include "common.h"

/* Layout inferred from the update and drawing functions. */
struct Pickup {
    u8 pad00[0xA0];
    s128 position;
    u8 padB0[0x158 - 0xB0];
    f32 remaining;
    u8 pad15C[0x16C - 0x15C];
    f32 changeTime;
    s32 state;
    f32 bob, speed, gravity;
};

/* The second virtual function tests a position and returns a byte. */
struct Shaker {
    virtual void slot0();
    virtual s32 contains(s128 position);
    f32 power;
};

extern "C" {
extern f32 D_00635488, D_0070C5B8;
extern u8 D_00698E48[];
f32 func_0036F548(void *, f32, f32);
void func_004D4EA0(Pickup *);
void func_004D4B28(Pickup *self, Shaker *shaker);
}

void func_004D4B28(Pickup *self, Shaker *shaker)
{
    if (shaker) {
        f32 power = shaker->power;
        if (power > 0.0f) {
            if (self->state == 0 && (u8)shaker->contains(self->position))
                self->state = 1;
            if (self->state == 1) {
                f32 dt = D_00635488;
                self->remaining = 7.0f;
                self->changeTime = 2.0f;
                if (self->bob == 0.0f) {
                    self->speed = func_0036F548(D_00698E48, 50.0f, 100.0f);
                    self->gravity = 980.0f;
                }
                self->bob += self->speed * dt;
                self->speed -= self->gravity * dt;
                if (self->bob <= 0.0f)
                    self->bob = 0.0f;
                if (power == D_0070C5B8) {
                    func_004D4EA0(self);
                    self->state = 2;
                }
            }
        } else {
            if (self->state == 1)
                func_004D4EA0(self);
            self->state = 0;
        }
    } else {
        self->state = 0;
        self->bob = 0.0f;
        self->speed = 0.0f;
        self->gravity = 0.0f;
    }
}
