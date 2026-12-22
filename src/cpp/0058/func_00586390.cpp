#include "common.h"

namespace {
/* Layout inferred from the stores below and from the shot states of this actor. */
struct State { void (*handler)(); s32 adjustment; };
struct Owner { u8 pad[4]; void *actor; };
struct Style { f32 size, limit; s32 count; s32 options; const char *effect; };
struct Handle {
    s16 slot, serial;
    Handle() { slot = -1; serial = -1; }
};
}

extern "C" {
extern const u128 D_0070AA80;
extern const State D_0070AA90;
extern const u8 D_006B1F88[];
}

namespace {
struct Motion {
    const void *vtable;
    u128 name;
    void *actor;
    void *next;
    /* matching device: byte flags instead of bool, here and in AirDash, which sets the order of the clears. */
    u8 started, finished, released;
    Motion(void *owner, const void *table)
    {
        actor = owner;
        name = D_0070AA80;
        started = 0;
        finished = 0;
        released = 0;
        next = 0;
        vtable = table;
    }
};
struct AirDash : Motion {
    Owner *owner;
    State update;
    Style style;
    s32 frames;
    u8 aimed, warned, fired;
    Handle effect, sound;
    f32 time, rising;
    AirDash(Owner *o, const Style &s, s32 aim)
        : Motion(o->actor, D_006B1F88), owner(o), update(D_0070AA90), style(s), frames(0), aimed(aim), warned(0),
          fired(0), time(0.0f), rising(0.0f)
    {
    }
};
}

inline void *operator new(unsigned int, void *memory) { return memory; }

/* Builds the air dash state in the given memory. */
extern "C" void func_00586390(void *memory, Owner *owner, const Style &style, s32 aim)
{
    new (memory) AirDash(owner, style, aim);
}
