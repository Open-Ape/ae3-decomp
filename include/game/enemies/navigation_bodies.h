#ifndef GAME_ENEMIES_NAVIGATION_BODIES_H
#define GAME_ENEMIES_NAVIGATION_BODIES_H

/*
 * Bodies that fly, roll and bounce without a turning motion of their own: a few points that are held at fixed distances from
 * each other. SoftTriangle (3 points) is for flat pieces, such as the debris of `zak_srb`; SoftBall (12 points, the corners
 * of an icosahedron) for bulky ones, such as parts of destroyed enemies and what the producers of enemies drop. Position and
 * rotation come out of the points.
 *
 * One frame of a body, as its owner does it: copy the body to `next`; next: addVelocity (gravity), move, keepShape, collide;
 * then body.follow(next), and getMatrix for the model.
 *
 * All velocities are units per frame, not per second.
 */

#include "game/types.h"

struct NavMatrix;

struct SoftPoint {
    simd::Vector position;      /* from the center of the body */
    simd::Vector velocity;      /* 0x10 */
};

struct SoftTriangle {
    SoftPoint points[3];        /* 0x00: points 0 and 1 are the ends of the base; their middle is the center */
    simd::Vector center;        /* 0x60: in the world */
    simd::Vector previousCenter; /* 0x70 */
    simd::Vector wall;          /* 0x80: the wall that was touched last: its normal and its distance from the origin */
    f32 base;                   /* 0x90: length between the points 0 and 1 */
    f32 side;                   /* 0x94: length of the two other sides */
    f32 radius;                 /* 0x98: distance of point 0 from the center */
};

/* sizeof is 0xA0. */

struct SoftBall {
    SoftPoint points[12];       /* 0x000: points 0 and 11 are opposite; their middle is the center */
    simd::Vector center;        /* 0x180: in the world */
    simd::Vector previousCenter; /* 0x190 */
    simd::Vector wall;          /* 0x1A0: the wall that was touched last: its normal and its distance from the origin */
    f32 radius;                 /* 0x1B0 */
    f32 nearDistance;           /* 0x1B4: the three distances between corners: along an edge, */
    f32 middleDistance;         /* 0x1B8: to the corners around the opposite one, */
    f32 farDistance;            /* 0x1BC: to the opposite one */
    simd::Vector *axes[3];      /* 0x1C0: the three corners that SoftBall_getMatrix takes: 0, 1 and 5 */
    s16 contacts;               /* 0x1CC: how many points were behind a wall so far; some owners stop the body at 30 */
    s16 turns;                  /* 0x1CE: how often the center turned by more than 60 degrees from one frame to the next */
};

extern "C" {
/* Puts the corners of the base form into place: axes of the matrix for size and rotation, position for the center. */
void SoftTriangle_place(SoftTriangle *self, const NavMatrix *matrix);
void SoftTriangle_move(SoftTriangle *self);
void SoftTriangle_shift(SoftTriangle *self, simd::Vector offset);
void SoftTriangle_setVelocity(SoftTriangle *self, simd::Vector velocity);
void SoftTriangle_addVelocity(SoftTriangle *self, simd::Vector velocity);
void SoftTriangle_setSpin(SoftTriangle *self, const NavMatrix *rotation);
void SoftTriangle_addSpin(SoftTriangle *self, const NavMatrix *rotation);
void SoftTriangle_keepShape(SoftTriangle *self);
void SoftTriangle_follow(SoftTriangle *self, const SoftTriangle *next);
s32 SoftTriangle_bounceOffFloor(SoftTriangle *self);
/* self is the body of the next frame, before the one of this frame. finder: the object that is not hit; may be 0. */
s32 SoftTriangle_collide(SoftTriangle *self, SoftTriangle *before, bool bounce, void *finder, u8 unknown);
void SoftTriangle_draw(const SoftTriangle *self);
void SoftTriangle_getMatrix(const SoftTriangle *self, NavMatrix *matrix);

void SoftBall_place(SoftBall *self, const NavMatrix *matrix);
void SoftBall_move(SoftBall *self);
void SoftBall_shift(SoftBall *self, simd::Vector offset);
void SoftBall_setVelocity(SoftBall *self, simd::Vector velocity);
void SoftBall_addVelocity(SoftBall *self, simd::Vector velocity);
void SoftBall_setSpin(SoftBall *self, const NavMatrix *rotation);
void SoftBall_addSpin(SoftBall *self, const NavMatrix *rotation);
void SoftBall_keepShape(SoftBall *self, f32 strength);
void SoftBall_follow(SoftBall *self, const SoftBall *next);
s32 SoftBall_bounceOffFloor(SoftBall *self);
s32 SoftBall_collide(SoftBall *self, SoftBall *before, bool bounce, void *finder, u8 unknown);
void SoftBall_draw(const SoftBall *self);
void SoftBall_getMatrix(const SoftBall *self, NavMatrix *matrix);
void SoftBall_getScaledMatrix(const SoftBall *self, NavMatrix *matrix);
}

#endif
