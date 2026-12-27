#ifndef GAME_ENEMIES_WARP_EFFECT_H
#define GAME_ENEMIES_WARP_EFFECT_H

#include "game/types.h"

/*
 * The hole through which new enemies come: two effects at one place, a ring that grows and shrinks and a core. The object that
 * creates the enemies has one for each of its points. It opens the hole, waits until it is open, and then makes the enemy; as long
 * as it keeps calling WarpEffect_open the hole stays open.
 */
struct WarpEffect {
    enum State {
        CLOSED = 0,
        OPENING = 1,                    /* for one second */
        OPEN = 2,                       /* until timeOpen is over */
        CLOSING = 3                     /* for one second; the core is no longer moved */
    };

    simd::Vector position;              /* 0x00 */
    s32 state;                          /* 0x10: State */
    f32 scale;                          /* 0x14: of the ring, 0 to 1 */
    f32 timer;                          /* 0x18: from 1 down to 0 while it opens and closes */
    f32 timeOpen;                       /* 0x1C: seconds that are left */
    u8 pad20[0x24 - 0x20];
    u32 ring;                           /* 0x24: the running effects */
    u32 core;                           /* 0x28 */
};                                      /* 0x30 */

extern "C" {
void WarpEffect_initialize(WarpEffect *self, const simd::Vector *position);
/* Opens it, or keeps it open for this many seconds from now on. */
void WarpEffect_open(WarpEffect *self, f32 seconds);
void WarpEffect_preDraw(WarpEffect *self);
void WarpEffect_update(WarpEffect *self);
}

#endif
