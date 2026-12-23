#include "common.h"

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Name { s128 a, b; };
struct Pose {
    u8 pad[0x30];
    s128 position, rotation;
    u8 pad50[0x10];
    s128 scale, velocity;
};
struct Slot { void (**vt)(Slot *, s32); };
struct Owner {
    u8 pad0[0x124];
    f32 limit;
    u8 pad128[0xF30 - 0x128];
    bool fF30;
    u8 padF31[7];
    f32 fade;
    u8 padF3C[0xF70 - 0xF3C];
    bool fF70;
    u8 padF71[3];
    Slot slot;
    u8 padF78[0x1000 - 0xF78];
    Pose *pose;
    u8 pad1004[0x10DC - 0x1004];
    bool f10DC;
};
struct EntityState { void *vt; u8 pad4[0x3C]; s32 f40; u8 pad44[0xC]; };
struct Self {
    u8 pad0[0x14];
    Owner *owner;
    u8 pad18[0x28];
    f32 time;
};
struct Object { void (**vt)(Object *); };

extern "C" {
void *_Znwj(u32);
/* matching device: the matched definition takes (item, time) and returns a pointer. A zero is also passed here. */
void func_0020BC3C(Pose *, s32, f32);
Object *func_0032161C();
Pose *func_003216BC();
Name Octaword_fromText(const char *);
void EntityState_construct_base(EntityState *, const Name &);
void func_003781D0(Self *, EntityState *);
/* matching device: the matched definition returns u8. s32 keeps the andi at the test. */
s32 func_0037D360();
f32 func_00381D58(f32);
s128 func_0044C3C8(s128, f32);
extern f32 D_00635488;
extern u8 VIdleState_006B5E68_vtable[];
extern const char D_0071AE80[];
}

/* Each setter stores a vector with a fixed W. */
static inline void setPosition(Pose *pose, const s128 &v) { pose->position = func_0044C3C8(v, 1.0f); }
static inline void setRotation(Pose *pose, const s128 &v) { pose->rotation = func_0044C3C8(v, 1.0f); }
static inline void setVelocity(Pose *pose, const s128 &v) { pose->velocity = func_0044C3C8(v, 0.0f); }
static inline void setScale(Pose *pose, const s128 &v) { pose->scale = func_0044C3C8(v, 0.0f); }

static inline void restorePose(Owner *owner)
{
    Pose *p = func_003216BC();
    if (p) {
        setPosition(owner->pose, p->position);
        setRotation(owner->pose, p->rotation);
        setVelocity(owner->pose, p->velocity);
        setScale(owner->pose, p->scale);
    }
}

extern "C" void VIdleState_006B5E68_create(Self *self)
{
    s32 skip = 0;
    self->time += D_00635488;
    if (!self->owner->fF30)
        skip = func_0037D360();
    if ((u8)skip) {
        restorePose(self->owner);
    } else {
        Owner *owner = self->owner;
        if (!(self->time > owner->limit && !owner->fF70) && owner->f10DC)
            return;
        restorePose(owner);
    }
    Object *o = func_0032161C();
    o->vt[6](o);
    f32 fade = func_00381D58(self->owner->fade);
    func_0020BC3C(func_003216BC(), 0, fade);
    self->owner->slot.vt[0](&self->owner->slot, 0);
    EntityState *next = (EntityState *)_Znwj(0x50);
    EntityState_construct_base(next, Octaword_fromText(D_0071AE80));
    next->f40 = 0;
    next->vt = VIdleState_006B5E68_vtable;
    func_003781D0(self, next);
}
