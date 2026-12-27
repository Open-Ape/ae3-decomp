#include "common.h"
#include "m2c_ee_packed.h"

struct Name { s128 lo, hi; };
struct Handle { s32 word[4]; };
struct Link { void (**vt)(Link *, s32); };
struct Actor {
    u8 pad[0x30];
    s128 position;
    u8 pad40[0x18];
    Link link;
    u8 pad5C[0x154];
    f32 limit;
    u8 pad1B4[0x19C];
    s128 rotation;
};
struct VBeginShaking { u8 pad[0x10]; f32 time; Actor *actor; u8 pad18[0x28]; bool started; };

extern "C" {
extern const char D_00717FD0[], D_00718080[], D_00718008[], D_00718098[], D_007180B0[];
f32 fastSin(f32);
void luaParam_setNamespace(const char *);
void luaParam_getName(Name *, const char *, const char *);
Handle *effects_playAt(Handle *, const Name &, s128);
s32 sound_playAt(const Name &, s128, s32, s32, u8, s32, u8, f32);
void *Dropable_VFalling_construct(void *);
void EntityState_changeTo(VBeginShaking *, void *);

void VBeginShaking_onUpdate(VBeginShaking *self)
{
    Handle handle;
    Name first, key, second;
    Actor *actor = self->actor;
    f32 angle = fastSin(self->time * 32.0f);
    s128 xy = m2c_ee_ppacw_bits(0.0f, angle);
    actor->rotation = m2c_ee_ppacw(m2c_ee_ppacw_bits(0.0f, 0.0f), xy);
    if (!self->started) {
        luaParam_setNamespace(D_00717FD0);
        luaParam_getName(&key, D_00718080, D_00718008);
        s128 pos = self->actor->position;
        first = key;
        effects_playAt(&handle, first, pos);
        self->started = true;
    }
    Actor *target = self->actor;
    if (target->limit < self->time) {
        target->link.vt[0](&target->link, 1);
        luaParam_setNamespace(D_00717FD0);
        s128 position = self->actor->position;
        luaParam_getName(&key, D_00718098, D_00718008);
        sound_playAt(key, position, 64, 64, 0, 0, 0, 1.0f);
        luaParam_getName(&key, D_007180B0, D_00718008);
        s128 pos = self->actor->position;
        second = key;
        effects_playAt(&handle, second, pos);
        void *event = ::operator new(0x90);
        Dropable_VFalling_construct(event);
        EntityState_changeTo(self, event);
    }
}
}
