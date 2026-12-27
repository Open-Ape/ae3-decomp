#ifndef GAME_GADGETS_TRACK_H
#define GAME_GADGETS_TRACK_H

/* Values that move from one number to another in a given time, along a curve. */

#include "game/gadgets/vector.h"
#include "game/player/mover.h"

/* Three angles by which something is turned in addition to where it looks. */
struct TurnTweens {
    AngleTween yaw, pitch, roll;

    /* matching device: the original calls this constructor. */
    inline TurnTweens() __attribute__((noinline));
};

extern "C" void AngleTween_construct(AngleTween *tween);   /* sets everything to 0 */

/* The same with a constructor. */
struct ClearedAngleTween : AngleTween {
    ClearedAngleTween() { AngleTween_construct(this); }
};

/* Where something looks: the direction along the ground, the same and the tilt as angles, and the turns beside it. A Mover has
 * the same fields from facing to lean. */
struct Heading {
    u128 direction;             /* length 1, y is 0 */
    ClearedAngleTween yaw;      /* 0x10 */
    ClearedAngleTween pitch;    /* 0x2C */
    ClearedAngleTween roll;     /* 0x48 */
    TurnTweens turns;           /* 0x64 */
} __attribute__((aligned(16)));

/* A tween that does nothing yet. The macros here are macros and not functions, because the compiler has to see every field as an
 * offset from the object that the tween is in. */
#define CLEAR_TWEEN(tween) \
    do { \
        (tween).time = 0.0f; \
        (tween).duration = 0.0f; \
        (tween).curve = 0; \
        (tween).value = 0.0f; \
        (tween).start = 0.0f; \
        (tween).end = 0.0f; \
    } while (0)

/* The same for an AngleTween. */
#define CLEAR_ANGLE_TWEEN(tween) \
    do { \
        (tween).time = 0.0f; \
        (tween).duration = 0.0f; \
        (tween).curve = 0; \
        (tween).way = ANGLE_SHORTER; \
        (tween).value = 0.0f; \
        (tween).start = 0.0f; \
        (tween).end = 0.0f; \
    } while (0)

/* Stops a tween at a number. */
#define HOLD_TWEEN(tween, number) \
    do { \
        (tween).start = (tween).end = (tween).value = (number); \
        (tween).duration = 0.0f; \
        (tween).time = 0.0f; \
    } while (0)

/* Sets a tween to one number and starts it towards another. */
#define START_TWEEN(tween, first, last, seconds, shape) START_TWEEN_BY(lesser, tween, first, last, seconds, shape)

/* The same with another function for the smaller of two numbers. */
#define START_TWEEN_BY(least, tween, first, last, seconds, shape) \
    do { \
        (tween).time = (tween).duration = 0.0f; \
        (tween).start = (tween).end = (tween).value = (first); \
        (tween).end = (last); \
        (tween).duration = (seconds); \
        (tween).time = least((tween).time, (seconds)); \
        (tween).curve = (shape); \
    } while (0)

/* Turns by an angle from where it is, also more than once around. */
#define START_TURN(track, last, seconds, shape) \
    do { \
        (track).time = 0.0f; \
        (track).duration = (seconds); \
        (track).start = (track).value; \
        (track).end = (last); \
        (track).time = lesser((track).time, (seconds)); \
        (track).curve = (shape); \
        (track).way = ANGLE_AS_GIVEN; \
    } while (0)

extern "C" {
f32 AngleTween_update(AngleTween *tween);           /* the same as Tween_update */
/* Turns to a direction with so many radians per second: along the ground, and up or down. */
void Heading_tiltTo(Heading *heading, Vector direction, f32 speed);
void Heading_update(Heading *heading);           /* calculates the direction from yaw */
f32 easeOut(f32 part);    /* gets slower: 2x - x * x */
}

inline TurnTweens::TurnTweens()
{
    CLEAR_ANGLE_TWEEN(yaw);
    CLEAR_ANGLE_TWEEN(pitch);
    CLEAR_ANGLE_TWEEN(roll);
}

#endif
