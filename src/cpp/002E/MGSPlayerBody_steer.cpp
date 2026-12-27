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
void MGSPlayerBody_turnInFirstPerson(Actor *);
void MGSPlayerBody_crawlInTunnel(Actor *);
void MGSPlayerBody_turnToLeftStick(Actor *);
void MGSPlayerBody_turnToRightStick(Actor *);
void MGSPlayerBody_crawlWithStick(Actor *);
void MGSPlayerBody_walkWithStick(Actor *);
}

extern "C" void MGSPlayerBody_steer(Actor *a)
{
    if (a->wait > 0)
        return;
    if (a->flags & 0x800000)
        MGSPlayerBody_turnInFirstPerson(a);
    else if (a->flags & 0x1000000)
        MGSPlayerBody_crawlInTunnel(a);
    else if (a->flags & 0x40)
        MGSPlayerBody_turnToLeftStick(a);
    else if (a->flags & 0x40000)
        MGSPlayerBody_turnToRightStick(a);
    else if (a->flags & 0x400000)
        MGSPlayerBody_crawlWithStick(a);
    else if (!a->Flag0())
        MGSPlayerBody_walkWithStick(a);
}
