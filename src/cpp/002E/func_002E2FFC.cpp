/* Actor state step: play the entry motion once, then fall back to the idle handler when the action ends. */
#include "common.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct State {
    u8 pad[0x6F4];
    s32 flags;
    u8 pad6F8[8];
    s32 action;
    u8 pad704[0x14];
    u8 active;
    f32 timer;
    u8 pad720[0x20];
    void (*next)(State *);
};

extern "C" {
extern Name D_006FF8B0;
f32 func_0054F6A4(State *, Name, f32, f32) throw();
int func_002E1E20(State *);
void func_002DD880(State *);
}

extern "C" void func_002E2FFC(State *self)
{
    if (self->timer == 0.0f)
        func_0054F6A4(self, D_006FF8B0, 1.0f, 0.0f);
    self->action = 28;
    if (func_002E1E20(self)) {
        self->active = 0;
    } else {
        self->flags |= 0x320;
        if (!self->active) {
            self->flags |= 0x10;
            self->timer = 0.0f;
            self->next = func_002DD880;
        }
    }
}
