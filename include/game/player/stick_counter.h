#ifndef GAME_PLAYER_STICK_COUNTER_H
#define GAME_PLAYER_STICK_COUNTER_H

/* Counts how often the right stick is pushed in a row. The class belongs to attack.cpp (0x0035166C); all names are ours. */

#include "game/gadgets/vector.h"

struct StickCounter;

/* Its table of virtual functions. */
struct StickMethods {
    void (*update)(StickCounter *);     /* 0035166C: once per frame */
    void (*reset)(StickCounter *);      /* 005B1A38: pushes and quietTime */
};

struct StickCounter {
    /* The constructor writes the table in the middle of the other members, so it is written out as a member. */
    const StickMethods *methods;
    f32 value;                      /* 0x04: `pushes` or, with mode 0, seconds */
    s32 levels;                     /* 0x08: length of levelStart */
    const f32 *levelStart;          /* 0x0C */
    f32 quietTime;                  /* 0x10: seconds without a push, probably */
    s32 pushes;                     /* 0x14 */
    f32 sincePush;                  /* 0x18: seconds */
    f32 longestPause;               /* 0x1C: after so many seconds without a push it starts again from 0 */
    s32 mode;                       /* 0x20: what value counts: 0 the time, 1 the pushes */
    u128 direction;                 /* 0x30: of the stick in the last frame */

    void update() { methods->update(this); }
    void reset() { methods->reset(this); }

    void clear()
    {
        value = 0.0f;
        reset();
    }
};                                  /* 0x40 */

extern "C" const StickMethods StickCounter_table;         /* the table of StickCounter */

#endif
