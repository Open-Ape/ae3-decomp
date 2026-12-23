/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Actor {
    u8 pad[0x200];
    f32 velocityTime, velocityDuration;
    u8 pad208[8];
    s128 velocity, velocityStart, velocityEnd;
    f32 climbTime, climbDuration;
    u8 pad248[4];
    f32 climb, climbStart, climbEnd;
    u8 pad258[0x48C - 0x258];
    s32 flags;
    u8 pad490[0x840 - 0x490];
    s32 mode;
};
/* An enumeration, so its store does not depend on the integer stores around it. */
enum Stage { STAGE_THROWN = 3 };
struct Owner {
    u8 pad[0xA8];
    Stage stage;
};
struct Action;
typedef s32 (Action::*State)();
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Owner *owner;
    State next;
    u8 pad38[8];
    Vec direction;
    u8 pad50[0x20];
    s32 delay;
};
struct Clip {
    u8 data[0x30];
};
struct Part {
    u8 pad[0x40];
    s32 enabled;
};
struct Node {
    u8 pad[0x140];
    Part *part;
};

extern "C" {
extern f32 D_00635484;
extern const State D_0070C350;
extern const char D_0070C358[];
void func_00345520(Actor *, f32);
void func_00350FA8(Clip *, const char *);
void *func_00344DA0(Actor *);
Node *func_0031AF8C(void *, Clip *, s32, f32);
Vec func_0034526C(Actor *);
void func_0034528C(Actor *, f32);
s128 func_0047DACC(s128, f32);
f32 func_0044C3A8(s128);
s32 func_00351218(Action *);
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the new Y before restoring the upper pair. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

/* Throws the actor backwards and up. */
extern "C" s32 func_0058FDB4(Action *self)
{
    Clip clip;
    Actor *actor = self->actor;
    actor->flags = 0x5038;
    actor->mode = 0x13;
    func_00345520(actor, -234.0f);
    self->delay = (s32)(D_00635484 * 0.1f);
    func_00350FA8(&clip, D_0070C358);
    func_0031AF8C(func_00344DA0(actor), &clip, 0, 1.0f)->part->enabled = 1;
    self->direction = func_0034526C(actor);
    func_0034528C(actor, 5.2359867f);
    Vec back;
    back = __builtin_mips5900_vmulf(15, self->direction, -60.0f, back);
    s128 velocity = SetY((s128)back, 30.0f);
    s128 flat = func_0047DACC(velocity, 0.0f);
    actor->velocity = flat;
    actor->velocityEnd = flat;
    actor->velocityStart = flat;
    actor->velocityDuration = 0.0f;
    actor->velocityTime = 0.0f;
    f32 climb = func_0044C3A8(velocity);
    actor->climb = climb;
    actor->climbEnd = climb;
    actor->climbStart = climb;
    actor->climbDuration = 0.0f;
    actor->climbTime = 0.0f;
    self->owner->stage = STAGE_THROWN;
    self->next = D_0070C350;
    return func_00351218(self);
}
