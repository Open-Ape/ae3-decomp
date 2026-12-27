#include "common.h"

typedef struct {
    u128 a, b;
} Name;

s32 Puppet_setMotion(void *, Name *, s32, s32, f32);
void Puppet_applyMotions(void *);
f32 Puppet_getMotionLength(void *, s32, s32);

typedef struct {
    u8 pad[0xC];
    void *model;
} Slot;

/* Starts a motion by its name for an actor, for example one of the camera monkey that has no number. */
void castKeeper_playNamedMotion(Slot *slots, s32 i, Name *name, f32 blend)
{
    f32 zero = 0.0f;
    Name copy = *name;
    void *m = slots[i].model;
    /* matching device: retain the zero in the FPU through the model load. */
    __asm__("" : "+r"(m) : "f"(zero));
    if (m != 0) {
        if (Puppet_setMotion(m, &copy, 0, 0, 1.0f)) {
            Puppet_applyMotions(m);
        }
        Puppet_getMotionLength(m, 0, 0);
    }
}
