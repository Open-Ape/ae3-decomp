#include "common.h"

/* Vector, timer and sound fields inferred from the owner calls. */
typedef struct {
    u8 *owner;
    u8 pad04[0x54];
    u8 f58;
    u8 pad59[0x17];
    u8 f70, f71;
    u8 pad72[14];
    s128 current, override, original;
    u8 padB0[0x28];
    s32 useOverride, timer;
    u8 padE0[4];
    f32 speed, turn;
    u8 padEC[0x28];
    s32 voiceLine;
    const char *soundName;
} State;

s128 func_0034526C(void *);
/* This call loads the turn constant into f12 as well as the vector into a1. */
void func_00355A50(void *, s128, f32);
void func_00353C74(State *);
void func_00345520(void *, f32);
/* The slot address is passed in a0 even though the check only reads a global. */
s32 func_00349E6C(void *);
void func_003497A8(void *, s32);
void func_00349B50(void *, const char *);

void func_00353B5C(State *self)
{
    self->f70 = 0;
    self->f71 = 0;
    u8 *owner = self->owner;
    self->f58 = 0;
    void *slot = owner + 0x3D0;
    s128 pos = func_0034526C(owner);
    s128 current = *(self->useOverride ? &self->override : &pos);

    self->original = pos;
    self->current = current;
    if (self->turn != 0.0f)
        func_00355A50(owner + 0xE0, current, 20.943947f);
    func_00353C74(self);
    func_00345520(owner, self->speed * -78.0f);
    *(s32 *)(owner + 0x844) = 0;

    if (func_00349E6C(slot))
        func_003497A8(slot, self->voiceLine);
    if (self->soundName)
        func_00349B50(slot, self->soundName);
    self->timer = 0;
}
