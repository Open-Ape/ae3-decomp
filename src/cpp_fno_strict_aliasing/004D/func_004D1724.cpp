/* matching device: -fno-strict-aliasing for retail register allocation and instruction order */
#include "common.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct Actor { u8 pad[0xF0]; bool active; };
struct Owner { u8 pad[0x40]; Actor *actor; };
extern "C" {
extern Name D_006DE400, D_006DE420, D_006DE440;
s32 func_00276B68(Actor *, Name, s32, s32, f32) throw();
f32 func_002773D4(Actor *, s32, s32);

static inline void play(Actor *actor, const Name &name)
{
    func_00276B68(actor, name, 0, 0, 0.0f);
    func_002773D4(actor, 0, 0);
}

void func_004D1724(Owner *self, s32 mode)
{
    switch (mode) {
    case 0: play(self->actor, D_006DE400); break;
    case 1: play(self->actor, D_006DE420); break;
    case 2: play(self->actor, D_006DE440); break;
    }
    if (mode == 2)
        self->actor->active = false;
}
}
