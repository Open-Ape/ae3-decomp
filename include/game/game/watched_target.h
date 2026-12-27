#ifndef GAME_GAME_WATCHED_TARGET_H
#define GAME_GAME_WATCHED_TARGET_H

#include "game/types.h"

/*
 * Something that a camera can follow. The camera asks it in every frame where it is. The player has one
 * (PlayerCameraTarget_get), the radar gets one for the monkey that it shows (transmitters_getWatched), and there are a few more.
 * C++ only. The name is not from the game; the table of virtual functions of this class is at 0x006ADCD8.
 */
struct WatchedTarget {
    virtual ~WatchedTarget() {}
    virtual simd::Vector getPosition() = 0;     /* 0x08 */
    virtual simd::Vector getDirection() = 0;    /* 0x0C: where it looks */
    virtual simd::Vector getMovement() = 0;     /* 0x10: how far it has moved since the last frame */
};

#endif
