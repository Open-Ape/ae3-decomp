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
void func_0037A738(f32 *, f32);
void func_0037A6DC(f32 *, f32);

void func_005C8C08(State *self)
{
    f32 limit = 0.6666666f;
    f32 a, b, c, d;
    switch (self->mode) {
    case 2:
    case 4:
        if (self->active) {
            limit = self->fast ? 0.5333333f : 0.6666666f;
            func_0037A738(&self->timer, 1.0f);
            if (self->timer > limit) {
                func_0037A6DC(&a, limit);
                self->timer = a;
            }
        } else {
            limit = self->fast ? 1.1999999f : 1.33333325f;
            func_0037A738(&self->timer, 1.0f);
            if (self->timer > limit) {
                func_0037A6DC(&b, limit);
                self->timer = b;
            }
        }
        break;
    case 3:
        if (self->active) {
            func_0037A738(&self->timer, 1.0f);
            if (self->timer > limit) {
                func_0037A6DC(&c, limit);
                self->timer = c;
            }
        } else if (self->timer > limit) {
            func_0037A738(&self->timer, 1.0f);
            if (self->timer > 1.33333325f)
                self->timer = 0.0f;
        } else {
            func_0037A6DC(&d, 0.0f);
            self->timer = d;
        }
        break;
    }
}
}
