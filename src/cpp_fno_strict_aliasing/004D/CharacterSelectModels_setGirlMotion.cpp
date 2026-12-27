/* matching device: -fno-strict-aliasing for retail register allocation and instruction order */
#include "common.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct Actor { u8 pad[0xF0]; bool active; };
struct Owner { u8 pad[0x44]; Actor *actor; };
extern "C" {
extern Name D_006DE460, D_006DE480, D_006DE4A0;
s32 Puppet_setMotion(Actor *, Name, s32, s32, f32) throw();
f32 Puppet_getMotionLength(Actor *, s32, s32);

static inline void play(Actor *actor, const Name &name)
{
    Puppet_setMotion(actor, name, 0, 0, 0.0f);
    Puppet_getMotionLength(actor, 0, 0);
}

/* Starts a motion of the girl: 0 standing, 1 marked, 2 chosen; the last one also clears a flag at +0xF0 of the model,
 * probably repetition. */
void CharacterSelectModels_setGirlMotion(Owner *self, s32 mode)
{
    switch (mode) {
    case 0: play(self->actor, D_006DE460); break;
    case 1: play(self->actor, D_006DE480); break;
    case 2: play(self->actor, D_006DE4A0); break;
    }
    if (mode == 2)
        self->actor->active = false;
}
}
