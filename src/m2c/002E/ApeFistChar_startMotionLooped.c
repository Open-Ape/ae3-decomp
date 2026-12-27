#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct Actor2EC {
    u8 pad[0xF0];
    _Bool active;
} Actor2EC;

typedef struct Motion2EC {
    u8 name[0x20];
    u128 pos;
} Motion2EC;

typedef struct Obj2EC {
    u8 pad0[0x250];
    Actor2EC *actor;
    f32 len;
    u8 pad258[0x28];
    u128 pos;
    u8 pad290[0x2A84];
    f32 f2D14;
    f32 f2D18;
    s32 f2D1C;
    s32 f2D20;
    Motion2EC *motion;
} Obj2EC;

s32 Puppet_setMotion(Actor2EC *actor, void *name, s32 a, s32 b, f32 t);
void Puppet_applyMotions(Actor2EC *actor);
f32 Puppet_getMotionLength(Actor2EC *actor, s32 a, s32 b);

/* Starts a motion on the actor and resets the blend state. */
void ApeFistChar_startMotionLooped(Obj2EC *self, Motion2EC *m)
{
    Actor2EC *actor;

    self->f2D20 = 0;
    actor = self->actor;
    self->motion = m;
    if (Puppet_setMotion(actor, m, 0, 0, 0.0f)) {
        Puppet_applyMotions(actor);
    }
    {
        f32 len = Puppet_getMotionLength(actor, 0, 0);
        Motion2EC *mo = self->motion;
        Actor2EC *a = self->actor;
        self->len = len;
        self->pos = mo->pos;
        self->f2D14 = 1.0f;
        self->f2D18 = 1.0f;
        a->active = 1;
    }
}
