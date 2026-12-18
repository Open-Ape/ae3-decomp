#include "common.h"

/* The actor roles and name layout are inferred from the two setup calls and 32-byte copy. */
struct Actor_001BA0AC {
    u8 pad[0xF0];
    u8 active;
};

struct Pair_001BA0AC {
    Actor_001BA0AC *first;
    Actor_001BA0AC *second;
    bool done;
};

struct Name_001BA0AC {
    u128 lo, hi;
};

extern "C" {
extern const Name_001BA0AC D_006D5F60;
void func_0027651C(Actor_001BA0AC *, u8);
s32 func_00276B68(Actor_001BA0AC *, const Name_001BA0AC *, s32, s32, f32);
void func_002767F4(Actor_001BA0AC *);
f32 func_002773D4(Actor_001BA0AC *, s32, s32);

void func_001BA0AC(Pair_001BA0AC *self)
{
    if (!self->first)
        return;

    func_0027651C(self->first, 0);
    func_0027651C(self->second, 1);
    Actor_001BA0AC *actor = self->second;
    actor->active = 0;

    Name_001BA0AC name;
    /* matching device: clear the fourth argument immediately before the first name store. */
    register s32 mode asm("a3");
    u128 lo = D_006D5F60.lo, hi = D_006D5F60.hi;
    asm("move %0,$0\n\tsq %2,%1" : "=&r"(mode), "=m"(name.lo) : "r"(lo));
    /* matching device: keep the second store in the call delay slot. */
    asm("" : "+r"(hi) : "r"(mode));
    name.hi = hi;
    if (func_00276B68(actor, &name, 0, mode, 0.0f))
        func_002767F4(actor);
    func_002773D4(actor, 0, 0);
    self->done = true;
}
}
