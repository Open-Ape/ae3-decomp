/* matching device: -fno-strict-aliasing keeps the actor load after the stores to the action. */
#include "common.h"

namespace {
/* Offsets inferred from the accesses below and from the neighbouring states of this actor. */
struct Actor { u8 pad[0x478]; bool locked; };
struct Owner { u8 pad[0xD0]; f32 charge; s32 shots; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Owner *owner;
    void (Action::*update)();
    s32 frames;
    u8 pad3C;
    bool turn, armed;
};

static inline bool ready(Owner *owner) { return owner->charge <= 0.0f && owner->shots > 0; }
}

extern "C" {
extern void (Action::*const D_0070AB40)();
s32 func_00343800(Actor *);
s32 func_003439A0(Actor *, s32);
s32 func_003443DC(Actor *);
s32 func_0033CD88(Actor *, s32);
s32 func_003278CC(Owner *, s32);
s32 func_00351218(Action *);
s32 func_005877B4(Action *);

/* Waits out the recovery frames, then fires again, turns or leaves the state. */
s32 func_0058765C(Action *self)
{
    Actor *actor = self->actor;
    if (--self->frames <= 0) {
        s32 turn = true;
        if (!func_00343800(actor)) {
            if (!func_003439A0(actor, 4))
                return func_0033CD88(actor, 8);
        } else {
            if (self->armed && ready(self->owner) && func_003439A0(actor, 2) && func_003443DC(actor))
                return func_003278CC(self->owner, 1);
            turn = func_003439A0(actor, 4);
        }
        if (turn) {
            self->turn = true;
            self->update = D_0070AB40;
            self->actor->locked = false;
            return func_00351218(self);
        }
    }
    return func_005877B4(self);
}
}
