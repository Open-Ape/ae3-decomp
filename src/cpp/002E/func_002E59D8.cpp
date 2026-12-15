/* State dispatch of an actor: nothing while the wait counter at 0x6EE is positive, else the handler for the
   first set state flag at 0x6F4, or the default handler when bit 0 is clear. */
#include "common.h"

struct Actor {
    u8 pad[0x6EE];
    s16 wait;
    u8 pad6F0[4];
    u32 flags;
    u8 Flag0() const { return flags & 1 ? 1 : 0; }
};

extern "C" {
void func_002E53CC(Actor *);
void func_002E5738(Actor *);
void func_002E524C(Actor *);
void func_002E50B8(Actor *);
void func_002E5424(Actor *);
void func_002E4EA8(Actor *);
}

extern "C" void func_002E59D8(Actor *a)
{
    if (a->wait > 0)
        return;
    if (a->flags & 0x800000)
        func_002E53CC(a);
    else if (a->flags & 0x1000000)
        func_002E5738(a);
    else if (a->flags & 0x40)
        func_002E524C(a);
    else if (a->flags & 0x40000)
        func_002E50B8(a);
    else if (a->flags & 0x400000)
        func_002E5424(a);
    else if (!a->Flag0())
        func_002E4EA8(a);
}
