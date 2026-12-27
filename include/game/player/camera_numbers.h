#ifndef GAME_PLAYER_CAMERA_NUMBERS_H
#define GAME_PLAYER_CAMERA_NUMBERS_H

/* What the views of the states (CameraRequest::apply) write into the camera. */

#include "game/player/mover.h"

/* The numbers of the camera that a view can set. For height and distance there are two speeds each. */
struct CameraLimits {
    f32 height;                 /* units above the ground, and how fast it gets there */
    f32 heightSpeed, heightSpeed2;
    f32 distance;               /* 0x0C: units from him */
    f32 distanceSpeed, distanceSpeed2;
    s32 flags;                  /* 0x18 */
    f32 unknown_1C, unknown_20;
};

struct CameraNumbers {
    u8 pad000[0x180];
    AngleTween yaw, pitch;      /* 0x180 */
    u8 pad1B8[0x1D4 - 0x1B8];
    Tween unknown_1D4;          /* 0x1D4 */
    u8 pad1EC[0x204 - 0x1EC];
    CameraLimits limits;        /* 0x204 */
    f32 unknown_228, unknown_22C;
};

#endif
