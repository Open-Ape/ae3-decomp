#include "common.h"
#include "game/enemies/PowerLoader.h"

struct Motion { s32 (**vt)(Motion *); };

extern "C" s128 PowerLoader_getPlayerPoint(PowerLoader *);

/* While the hammer spins, keeps the target point on the player; otherwise clears the blocked flag of the path mover. */
extern "C" s32 PowerLoader_updateImpulse(PowerLoader *self)
{
    Motion *m = self->motion;
    /* matching device: reload the receiver for the virtual call. */
    __asm__("" : "+r"(m));
    if (m->vt[2](self->motion) == 1)
        self->hit = PowerLoader_getPlayerPoint(self);
    else
        self->flag = 0;
    return 0;
}
