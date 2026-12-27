#include "common.h"

struct S_002C68B4 {
    u8 pad0[0x208];
    f32 angle;
    f32 speed;
    f32 target;
    f32 rate;
    u8 pad218[0x68];
    u32 frozen : 1;
    bool IsFrozen() const { return frozen; }
};

/* Moves the angle of the two drills on in each frame, in radians, with a speed that changes gradually; stands still if
 * bit 0 of the flags is set. */
extern "C" void MGSMetalBody_turnDrills(S_002C68B4 *p)
{
    if (!p->IsFrozen()) {
        p->speed = (p->target - p->speed) * p->rate + p->speed;
        p->angle += p->speed;
        if (p->angle > 3.1415927f) {
            p->angle -= 6.2831855f;
        }
    }
}
