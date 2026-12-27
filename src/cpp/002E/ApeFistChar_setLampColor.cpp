#include "common.h"

/* The byte view lets the quadword copies alias every other field, as in the game's own type. */
struct Name {
    union {
        char text[32];
        u128 q[2];
    };
    Name &operator=(const Name &o)
    {
        q[0] = o.q[0];
        q[1] = o.q[1];
        return *this;
    }
};
struct Handle { s16 id, generation; };
struct Model;

struct Actor {
    u8 pad0[0x250];
    Model *model;
    u8 pad254[0xC];
    u128 position;
    u8 pad270[0x24];
    s32 motion;
    Handle effect;
};

extern "C" {
extern const Name D_007017F0, D_00701810, D_00701830, D_00701850, D_00701870, D_00701890;
extern const Name D_007018B0, D_007018D0, D_007018F0, D_00701910, D_00701930;
s32 EffectHandle_isAlive(Handle *);
void EffectHandle_remove(Handle *);
void *effects_playAt(Handle *, const Name &, u128);
s32 Puppet_replaceTexture(Model *, const Name &, const Name &);
}

/* Gives the lamp of the ape a color and glow: 0 blue as normal, 1 yellow for guarding, 2 red for being hurt, 3 red
 * without glow when knocked out. */
extern "C" void ApeFistChar_setLampColor(Actor *self, s32 motion)
{
    Handle *effect = &self->effect;
    if (EffectHandle_isAlive(effect))
        EffectHandle_remove(effect);
    /* The calls share two temporaries and the result, and retain separate argument copies. */
    Name a, b;
    Handle handle;
    Name first, second, third;
    switch (motion) {
    case 0:
        a = D_007017F0;
        b = D_00701810;
        Puppet_replaceTexture(self->model, b, a);
        first = b = D_00701830;
        effects_playAt(&handle, first, self->position);
        self->effect = handle;
        break;
    case 1:
        b = D_00701850;
        a = D_00701870;
        Puppet_replaceTexture(self->model, a, b);
        second = b = D_00701890;
        effects_playAt(&handle, second, self->position);
        self->effect = handle;
        break;
    case 2:
        b = D_007018B0;
        a = D_007018D0;
        Puppet_replaceTexture(self->model, a, b);
        third = b = D_007018F0;
        effects_playAt(&handle, third, self->position);
        self->effect = handle;
        break;
    case 3:
        b = D_00701910;
        a = D_00701930;
        Puppet_replaceTexture(self->model, a, b);
        break;
    }
    self->motion = motion;
}
