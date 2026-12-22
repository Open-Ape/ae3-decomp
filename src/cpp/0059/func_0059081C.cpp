#include "common.h"

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Actor {
    u8 pad[0x3D0];
    u8 sound[0x48C - 0x3D0];
    s32 flags;
    u8 pad490[0x840 - 0x490];
    s32 mode;
};
struct Owner {
    u8 pad[0xA4];
    s32 hits;
};
struct Screen {
    u8 pad[0x133];
    bool hidden;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[0x194 - 0x24];
    Owner *owner;
    u8 pad198;
    u8 grounded;
    u8 pad19A[2];
    s32 delay, period;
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
extern Screen *D_00697158;
extern const char D_0070C458[], D_0070C468[], D_0070C478[];
void func_00345520(Actor *, f32);
s32 func_00343800(Actor *);
void func_00346498(Actor *, f32);
void func_00350FA8(Clip *, const char *);
void *func_00344DA0(Actor *);
Node *func_0031AF8C(void *, Clip *, s32, f32);
void func_00329374(Screen *, s32, bool);
void func_003497A8(void *, s32);
void func_00349B50(void *, const char *);
void func_0020C0F8(f32, f32, f32, f32);
void func_00348C24(void *, s32);
}

static inline bool HasHits(Owner *owner)
{
    return owner->hits > 0;
}

/* Starts the landing or hovering animation with its shake and sound. */
extern "C" void func_0059081C(Action *self)
{
    Actor *actor = self->actor;
    Clip clip;
    actor->mode = 0x20;
    func_00345520(actor, -156.0f);
    const char *name;
    s32 grounded = func_00343800(actor);
    self->grounded = grounded;
    if (grounded) {
        func_00346498(actor, 30.0f);
        name = D_0070C468;
        actor->flags &= ~0x20;
    } else {
        name = D_0070C458;
    }
    void *sound = actor->sound;
    func_00350FA8(&clip, name);
    func_0031AF8C(func_00344DA0(actor), &clip, 5, 1.0f)->part->enabled = 1;
    func_00329374(D_00697158, 1, HasHits(self->owner));
    D_00697158->hidden = false;
#ifdef VERSION_SCPS_15096
    func_003497A8(sound, 0x2F);
#else
    func_003497A8(sound, 0x30);
#endif
    func_00349B50(sound, D_0070C478);
    func_0020C0F8(0.3f, 2.0f, 0.3f, 0.0f);
    func_00348C24(sound, 4);
    self->period = 17;
    self->delay = (s32)(D_00635484 * 0.3f);
}
