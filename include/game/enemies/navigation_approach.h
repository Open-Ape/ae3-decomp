#ifndef GAME_ENEMIES_NAVIGATION_APPROACH_H
#define GAME_ENEMIES_NAVIGATION_APPROACH_H

/*
 * One step toward a goal, for things that change evenly from frame to frame: a number, a position, a direction, an angle.
 * Each function returns the new value, and exactly the goal when it is near enough. step is the most that one call changes,
 * so callers give a speed times the seconds of the frame.
 */

#include "game/types.h"

extern "C" {
f32 approachValue(f32 value, f32 goal, f32 step);
simd::Vector approachPoint(const simd::Vector *point, const simd::Vector *goal, f32 step);
/* Directions of length 1; angle in radians. */
simd::Vector approachDirection(const simd::Vector &direction, const simd::Vector &goal, f32 angle);
/* Angles in radians from -pi to pi, the shorter way around. */
f32 approachAngle(f32 angle, f32 goal, f32 step);
}

#endif
