#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
struct Name { v4si a, b; };
struct EntityState {
    void *vtable;
    u8 pad[0x3C];
    bool flag;
    u8 tail[0xF];
};
struct Slot { void (**vt)(Slot *, s32); };
struct Actor {
    u8 pad[0x30];
    s128 pos;
    u8 pad40[0x18];
    Slot slot;
    u8 pad5C[0x368];
    u8 flag;
};
struct Dropable_VWaitingIdle { u8 pad[0x14]; Actor *actor; };

extern "C" {
extern u8 VBeginShaking_vtable[];
extern const char D_00717FD0[], D_00717FF0[], D_00718008[], D_00718010[];
s32 DropableEntity_isAnyTriggerOn(Actor *);
void luaParam_setNamespace(const char *);
Name luaParam_getName(const char *, const char *);
Name Octaword_fromText(const char *);
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32);
void *_Znwj(u32);
void EntityState_construct_base(EntityState *, const Name &);
void EntityState_changeTo(Dropable_VWaitingIdle *, EntityState *);
}

/* Keeps its own switch off and waits; once a watched trigger is on or something touches the object, plays a sound and
 * begins to shake. */
extern "C" void Dropable_VWaitingIdle_onPreDraw(Dropable_VWaitingIdle *self)
{
    Actor *actor = self->actor;
    actor->slot.vt[0](&actor->slot, 0);
    Actor *target = self->actor;
    if (target->flag || DropableEntity_isAnyTriggerOn(target)) {
        luaParam_setNamespace(D_00717FD0);
        s128 pos = self->actor->pos;
        sound_playAt(luaParam_getName(D_00717FF0, D_00718008), pos, 64, 64, 0, 0, 0, 1.0f);
        EntityState *action = (EntityState *)_Znwj(sizeof(EntityState));
        EntityState_construct_base(action, Octaword_fromText(D_00718010));
        action->flag = false;
        action->vtable = VBeginShaking_vtable;
        EntityState_changeTo(self, action);
    }
}
