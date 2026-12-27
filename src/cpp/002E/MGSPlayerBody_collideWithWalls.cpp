#include "common.h"

struct Obj {
    u8 pad[0x6F4];
    u32 flags;
};

extern "C" {
void MGSPlayerBody_moveAlongWallOrLedge(Obj *, bool);
void MGSPlayerBody_collideCrawling(Obj *, bool);
void MGSPlayerBody_collideInBox(Obj *, bool);
void MGSPlayerBody_collideStanding(Obj *, bool);
}

/* Corrects the movement of this frame at walls, in the way that fits standing, crawling, being in the box or being at
 * a wall. */
extern "C" void MGSPlayerBody_collideWithWalls(Obj *o, bool on)
{
    u32 flags = o->flags;

    if ((bool)(flags & 1))
        MGSPlayerBody_moveAlongWallOrLedge(o, on);
    else if (flags & 0x400000)
        MGSPlayerBody_collideCrawling(o, on);
    else if (flags & 0x2000)
        MGSPlayerBody_collideInBox(o, on);
    else
        MGSPlayerBody_collideStanding(o, on);
}
