#ifndef GAME_PLAYER_MOVER_FUNCTIONS_H
#define GAME_PLAYER_MOVER_FUNCTIONS_H

/* More functions of Mover (mover.h) and of the glides in it. */

#include "game/gadgets/track.h"
#include "game/player/mover.h"

extern "C" {
/* `facing` is &mover.facing, the direction with the three angles after it (Heading, track.h). */
void Heading_stop(u128 *facing);                                        /* keeps the direction of now */
void Heading_start(u128 *facing, u128 direction, TweenCurve curve, f32 speed); /* turns there, radians per second */

u128 Mover_turnToPoint(Mover *self, u128 point, f32 speed);             /* returns the direction */
void Mover_steerTo(Mover *self, Vector point, f32 keep, f32 speed);     /* speed = speed * keep + direction to the point * speed */

void PointTween_throwTo(PointTween *self, u128 from, u128 to, f32 seconds, f32 height);
s32 PointTween_keepAway(PointTween *self, Vector center, f32 distance);   /* returns 1 if the point was moved */
s32 PointTween_keepWithin(PointTween *self, Vector center, f32 distance); /* the same */

void VectorTween_construct(VectorTween *self);
f32 getAngleOf(f32 x, f32 y);                                           /* the angle of a direction, as atan2(y, x) */
}

#endif
