#ifndef GAME_PLAYER_MOVER_H
#define GAME_PLAYER_MOVER_H

/*
 * Mover: where a thing is, where it looks and how fast it goes. The player, the genie and the radio-controlled car are moved
 * with it. Every value can glide: it runs from start to end within a time, along a curve. Setting it at once puts the new
 * value into all three and sets the times to 0.
 *
 * Its functions are in the original file player/riding (0x003554D4 to 0x00356894) and in player/normal (tweens). The names
 * are ours.
 */

#include "game/player/vectors.h"

/* Turns the part of the time that is over (0 to 1) into the part of the way: easeInOutEarly, easeLinear, easeBump. */
typedef f32 (*TweenCurve)(f32 part);

/* A number on its way from start to end. */
struct Tween {
    f32 time, duration;     /* seconds */
    TweenCurve curve;
    f32 value;              /* 0x0C: now */
    f32 start, end;
};

/* Which way an angle goes. */
enum AngleWay {
    ANGLE_SHORTER = 0,      /* never more than half a turn */
    ANGLE_AS_GIVEN = 1      /* to `end` as it is, also more than once around */
};

/* An angle in radians. */
struct AngleTween {
    f32 time, duration;
    TweenCurve curve;
    AngleWay way;           /* 0x0C */
    f32 value;              /* 0x10 */
    f32 start, end;
};

/* A vector. For positions only x and z are used. */
struct VectorTween {
    f32 time, duration;
    TweenCurve curve;
    u8 pad0C[4];
    u128 value;             /* 0x10 */
    u128 start, end;
};

/* A number that is 0 until it is started. */
struct ZeroTween : Tween {
    ZeroTween()
    {
        time = 0.0f;
        duration = 0.0f;
        curve = 0;
        value = 0.0f;
        start = 0.0f;
        end = 0.0f;
    }
};

/* A point or a speed: x and z glide together, the height for itself. */
struct PointTween {
    VectorTween flat;
    Tween height;           /* 0x40 */
};                          /* 0x60 */

struct Mover {
    PointTween position;
    PointTween offset;      /* 0x60: the model stands this far from the position */
    u128 shift;             /* 0xC0: the same for one frame */
    u128 facing;            /* 0xD0: where the thing looks: horizontal, of length 1 */
    AngleTween facingAngle; /* 0xE0: the same as an angle around the y axis */
    AngleTween unknown_FC, unknown_118;
    AngleTween turn;        /* 0x134: the model is turned against facing: around y, */
    AngleTween tilt;        /* 0x150: around x (forward and back) */
    AngleTween lean;        /* 0x16C: and around z (to the side, in curves) */
    PointTween scale;       /* 0x190 */
    PointTween velocity;    /* 0x1F0: units per second */
    u128 pivot;             /* 0x250: the point above the position around which the model is turned and scaled */
    u128 shake;             /* 0x260: a random offset, new in each frame */
    AxisMatrix matrix;      /* 0x270: the result, for the model */
    AxisMatrix *place;      /* 0x2B0: if set, the next Mover_makeMatrix takes this place instead and clears the pointer */
    Tween shakeSize;        /* 0x2B4 */
};                          /* 0x2D0 */

extern "C" {
void Mover_construct(Mover *self);                            /* the constructor */
void Mover_reset(Mover *self);                            /* no offset, no turning, scale 1 */
void Mover_update(Mover *self);                            /* moves all glides on by one frame */
void Mover_makeMatrix(Mover *self, u128 offset);               /* makes the matrix */
void Mover_moveWith(Mover *self, const void *matrix);        /* moves and turns the thing along with a matrix */
void Mover_shake(Mover *self);                            /* a new shake */
void Mover_turnToCamera(Mover *self, f32 speed, f32 angle);      /* turns it to the camera, plus an angle */
void Heading_set(u128 *facing, u128 direction);           /* &mover.facing: looks into a direction at once */
void Heading_turnTo(u128 *facing, u128 direction, f32 speed); /* &mover.facing: turns to a direction, radians per second */

f32 Tween_update(Tween *self);                             /* moves a tween on by one frame; returns how much the value changed */
f32 Tween_getPart(Tween *self, f32 time);                   /* the part of the way at a time: 1.0 when it is over */
Vec VectorTween_update(VectorTween *self);                   /* the same */
void VectorTween_start(VectorTween *self, u128 end, TweenCurve curve, f32 duration);
void VectorTween_push(VectorTween *self, u128 change, f32 limit); /* adds a change, up to a length */
void VectorTween_scale(VectorTween *self, u128 factors);        /* multiplies x and z */
void PointTween_start(PointTween *self, u128 end, TweenCurve curve, f32 duration);
void PointTween_startFrom(PointTween *self, u128 start, u128 end, TweenCurve curve, f32 duration);
f32 angleDifference(f32 from, f32 to);                      /* the shorter way, -pi to pi */
f32 AngleTween_update(AngleTween *self);
void AngleTween_start(AngleTween *self, TweenCurve curve, f32 to, f32 speed);   /* radians per second */
f32 AngleTween_turn(AngleTween *self, f32 speed, f32 lowest, f32 highest);      /* turns at once by the speed for one frame */
f32 easeInOut(f32 part);
f32 easeInOutEarly(f32 part);
f32 easeLinear(f32 part);
f32 easeIn(f32 part);
f32 easeBump(f32 part);
}

#endif
