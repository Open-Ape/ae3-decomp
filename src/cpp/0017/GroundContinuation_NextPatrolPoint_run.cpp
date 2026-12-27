// GroundContinuation_NextPatrolPoint_run: counts updates; at the limit it restarts the count and, for the clip named by D_006CEFD0,
// steps the second state machine. Always steps the main one.
#include "common.h"
#include "name_compare.h"

struct Name {
    struct { u128 a, b; } v;
};
struct Clip {
    u8 pad0[0x20];
    Name name;
    bool Is(const Name &n) const { return sameName(name.v.a, n.v.a) && sameName(name.v.b, n.v.b); }
};
struct Data {
    u8 pad0[0x10];
    Clip *clip;
    u8 pad14[0x144];
    s32 limit;
};
struct Actor {
    u8 pad0[8];
    Data *data;
    u8 padC[0x10];
    s32 mode;
    u8 pad20[0x49C];
    u8 machine[0x198];
    s32 count;
};

extern "C" const Name D_006CEFD0;
extern "C" s32 enemy_idle_Machine_dispatch(void *, s32);
extern "C" s32 zak_gnd_Machine_dispatch(void *, s32);

extern "C" void GroundContinuation_NextPatrolPoint_run(void *unused, void *machine, Actor *self)
{
    if (++self->count >= self->data->limit) {
        Clip *clip = self->data->clip;
        self->count = 0;
        Name name = D_006CEFD0;
        if (clip->Is(name)) {
            if (self->mode != 1)
                self->mode = 0;
            enemy_idle_Machine_dispatch(self->machine, 1);
        }
    }
    zak_gnd_Machine_dispatch(machine, 0x10);
}
