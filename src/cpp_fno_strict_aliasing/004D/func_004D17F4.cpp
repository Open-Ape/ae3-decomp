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
s32 func_00276B68(Actor *, Name, s32, s32, f32) throw();
f32 func_002773D4(Actor *, s32, s32);

static inline void play(Actor *actor, const Name &name)
{
    func_00276B68(actor, name, 0, 0, 0.0f);
    func_002773D4(actor, 0, 0);
}

void func_004D17F4(Owner *self, s32 mode)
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
