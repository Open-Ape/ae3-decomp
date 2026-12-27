#include "common.h"

extern const void *Elephant_ExplosionTimerContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&Elephant_ExplosionTimerContinuation_vtable) {}
};

struct Sub {
    u8 pad[0xA2];
    bool flag;
    u8 padA3;
    s32 count;
};

struct Self {
    u8 pad[0x38];
    Sub *sub;
    u8 pad3C[0x634 - 0x3C];
    f32 a;
    f32 b;
    s32 mode;
    u8 pad640[0x648 - 0x640];
    Handler *handler;
    u8 steps[1];
};

extern "C" int enemy_ActionMachine_dispatch(void *, int);

/* Is called when the motion of breaking down is over; starts the countdown of one second to the explosion. */
extern "C" void Elephant_DestructionAnimContinuation_run(void *, void *, Self *self)
{
    static Handler handler;
    f32 k;
    self->sub->count = 0;
    self->sub->flag = 0;
    k = 0.2f;
    self->b = k;
    self->a = k;
    self->mode = 5;
    enemy_ActionMachine_dispatch(self->steps, 3);
    enemy_ActionMachine_dispatch(self->steps, 1);
    self->handler = &handler;
    enemy_ActionMachine_dispatch(self->steps, 3);
}
