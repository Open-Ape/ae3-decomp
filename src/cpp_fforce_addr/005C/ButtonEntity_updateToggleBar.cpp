#include "common.h"

/* matching device: -fforce-addr schedules the timer address before the step constant. */

/* The switch updates the same timer with different limits. */
struct State {
    u8 pad[0x254];
    bool active;
    u8 pad255[0x67];
    s32 mode;
    u8 pad2C0[0x1A4];
    f32 timer;
    u8 pad468[4];
    bool fast;
};

extern "C" {
void Timer_advance(f32 *, f32);
void Timer_set(f32 *, f32);

/* Moves the animation time of a toggle switch forward to the place that belongs to on or off, in seconds. */
void ButtonEntity_updateToggleBar(State *self)
{
    f32 limit = 0.6666666f;
    f32 a, b, c, d;
    switch (self->mode) {
    case 2:
    case 4:
        if (self->active) {
            limit = self->fast ? 0.5333333f : 0.6666666f;
            Timer_advance(&self->timer, 1.0f);
            if (self->timer > limit) {
                Timer_set(&a, limit);
                self->timer = a;
            }
        } else {
            limit = self->fast ? 1.1999999f : 1.33333325f;
            Timer_advance(&self->timer, 1.0f);
            if (self->timer > limit) {
                Timer_set(&b, limit);
                self->timer = b;
            }
        }
        break;
    case 3:
        if (self->active) {
            Timer_advance(&self->timer, 1.0f);
            if (self->timer > limit) {
                Timer_set(&c, limit);
                self->timer = c;
            }
        } else if (self->timer > limit) {
            Timer_advance(&self->timer, 1.0f);
            if (self->timer > 1.33333325f)
                self->timer = 0.0f;
        } else {
            Timer_set(&d, 0.0f);
            self->timer = d;
        }
        break;
    }
}
}
