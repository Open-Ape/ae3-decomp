#include "common.h"

struct Anim2EB {
    u8 pad[0x20];
    u128 f20;
};

struct Actor2EB {
    u8 pad[0xF0];
    bool bF0;
};

struct Obj2EB {
    u8 pad[0x250];
    Actor2EB *f250;
    f32 f254;
    u8 pad258[0x28];
    u128 f280;
    u8 pad290[0x2A84];
    f32 f2D14;
    f32 f2D18;
    s32 pad2D1C;
    s32 f2D20;
    Anim2EB *f2D24;
};

extern "C" {
s32 Puppet_setMotion(Actor2EB *, const Anim2EB &, s32, s32, f32) throw();
void Puppet_applyMotions(Actor2EB *) throw();
f32 Puppet_getMotionLength(Actor2EB *, s32, s32) throw();
}

/* Starts a motion of the fighter's tables from the beginning, without repeating it, together with the movement that
 * belongs to it. */
extern "C" void ApeFistChar_startMotionOnce(Obj2EB *self, Anim2EB *anim)
{
    Actor2EB *a;

    self->f2D20 = 0;
    self->f2D24 = anim;
    a = self->f250;
    if (Puppet_setMotion(a, *anim, 1, 0, 0.0f))
        Puppet_applyMotions(a);
    self->f254 = Puppet_getMotionLength(a, 0, 0);
    self->f280 = self->f2D24->f20;
    self->f2D14 = 1.0f;
    self->f250->bF0 = false;
    self->f2D18 = 1.0f;
}
