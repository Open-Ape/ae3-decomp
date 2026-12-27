#ifndef GAME_ENEMIES_NAVIGATION_SPEED_H
#define GAME_ENEMIES_NAVIGATION_SPEED_H

#include "common.h"

/*
 * A way that begins and ends at rest: speeding up, steady speed, braking just as fast. Jumps and attacks of the enemies use
 * one for the way forward and one for the height. If the way is too short for the full speed, there is no steady part.
 */
struct SpeedCurve {
    f32 distance;           /* 0x00: the whole way */
    f32 speed;              /* 0x04: the highest speed that is reached, in units per second */
    f32 acceleration;       /* 0x08: in units per second squared */
    f32 speedUpTime;        /* 0x0C: seconds of speeding up, and of braking at the end */
    f32 brakeStart;         /* 0x10: when the braking begins; the way takes brakeStart + speedUpTime seconds */
};

extern "C" {
void SpeedCurve_set(SpeedCurve *self, f32 distance, f32 speed, f32 acceleration);
f32 SpeedCurve_getDistance(const SpeedCurve *self, f32 time);
}

#endif
