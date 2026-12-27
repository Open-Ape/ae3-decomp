#include "common.h"
#include "game/objects/VInrangeEffective.h"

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
struct Object { void (**vt)(Object *); };

extern "C" {
void *_Znwj(u32);
/* matching device: the matched definition takes (item, time) and returns a pointer. A zero is also passed here. */
void cameras_change(Pose *, s32, f32);
Object *playerCamera_findInterface();
Pose *playerCamera_find();
Name Octaword_fromText(const char *);
void EntityState_construct_base(EntityState *, const Name &);
void EntityState_changeTo(VInrangeEffective *, EntityState *);
/* matching device: the matched definition returns u8. s32 keeps the andi at the test. */
s32 trapSingle_isInDemo();
f32 rangeCamera_getBlendTime(f32);
s128 simd_withW(s128, f32);
extern f32 game_pictureTime;
extern u8 RangeCamera_VIdleState_vtable[];
extern const char D_0071AE80[];
}

/* Each setter stores a vector with a fixed W. */
static inline void setPosition(Pose *pose, const s128 &v) { pose->position = simd_withW(v, 1.0f); }
static inline void setRotation(Pose *pose, const s128 &v) { pose->rotation = simd_withW(v, 1.0f); }
static inline void setVelocity(Pose *pose, const s128 &v) { pose->velocity = simd_withW(v, 0.0f); }
static inline void setScale(Pose *pose, const s128 &v) { pose->scale = simd_withW(v, 0.0f); }

static inline void restorePose(Owner *owner)
{
    Pose *p = playerCamera_find();
    if (p) {
        setPosition(owner->pose, p->position);
        setRotation(owner->pose, p->rotation);
        setVelocity(owner->pose, p->velocity);
        setScale(owner->pose, p->scale);
    }
}

/* Gives the view back to the player camera when the player has left the range, the camera is switched off or a
 * cutscene of the stage runs, and returns to the idle state. */
extern "C" void VInrangeEffective_onUpdate(VInrangeEffective *self)
{
    s32 skip = 0;
    self->time += game_pictureTime;
    if (!((Owner *)self->owner)->fF30)
        skip = trapSingle_isInDemo();
    if ((u8)skip) {
        restorePose((Owner *)self->owner);
    } else {
        Owner *owner = (Owner *)self->owner;
        if (!(self->time > owner->limit && !owner->fF70) && owner->f10DC)
            return;
        restorePose(owner);
    }
    Object *o = playerCamera_findInterface();
    o->vt[6](o);
    f32 fade = rangeCamera_getBlendTime(((Owner *)self->owner)->fade);
    cameras_change(playerCamera_find(), 0, fade);
    ((Owner *)self->owner)->slot.vt[0](&((Owner *)self->owner)->slot, 0);
    EntityState *next = (EntityState *)_Znwj(0x50);
    EntityState_construct_base(next, Octaword_fromText(D_0071AE80));
    next->f40 = 0;
    next->vt = RangeCamera_VIdleState_vtable;
    EntityState_changeTo(self, next);
}
