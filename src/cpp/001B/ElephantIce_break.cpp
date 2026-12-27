#include "common.h"

/* The actor roles and name layout are inferred from the two setup calls and 32-byte copy. */
struct Actor_001BA0AC {
    u8 pad[0xF0];
    u8 active;
};

struct Pair_001BA0AC {
    Actor_001BA0AC *first;
    Actor_001BA0AC *second;
    bool done;
};

struct Name_001BA0AC {
    u128 lo, hi;
};

extern "C" {
extern const Name_001BA0AC D_006D5F60;
void Puppet_show(Actor_001BA0AC *, u8);
s32 Puppet_setMotion(Actor_001BA0AC *, const Name_001BA0AC *, s32, s32, f32);
void Puppet_applyMotions(Actor_001BA0AC *);
f32 Puppet_getMotionLength(Actor_001BA0AC *, s32, s32);

/* Lets the ice around the mammoth burst when the mammoth wakes up: replaces the whole block by the broken one and
 * plays its motion. */
void ElephantIce_break(Pair_001BA0AC *self)
{
    if (!self->first)
        return;

    Puppet_show(self->first, 0);
    Puppet_show(self->second, 1);
    Actor_001BA0AC *actor = self->second;
    actor->active = 0;

    Name_001BA0AC name;
    /* matching device: clear the fourth argument immediately before the first name store. */
    register s32 mode asm("a3");
    u128 lo = D_006D5F60.lo, hi = D_006D5F60.hi;
    asm("move %0,$0\n\tsq %2,%1" : "=&r"(mode), "=m"(name.lo) : "r"(lo));
    /* matching device: keep the second store in the call delay slot. */
    asm("" : "+r"(hi) : "r"(mode));
    name.hi = hi;
    if (Puppet_setMotion(actor, &name, 0, mode, 0.0f))
        Puppet_applyMotions(actor);
    Puppet_getMotionLength(actor, 0, 0);
    self->done = true;
}
}
