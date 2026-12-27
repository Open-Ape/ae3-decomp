#ifndef GAME_ENEMIES_CLUT_ANIMATION_H
#define GAME_ENEMIES_CLUT_ANIMATION_H

#include "game/types.h"

/*
 * ClutAnimation (original name; a CLUT is the table of colors of a texture): lets the colors of a texture change without end, for
 * example the lights and the eyes of an enemy. It goes through a list of clips. Each clip names a texture with the same picture in
 * other colors, and in the time of the clip its colors turn into those of the next one.
 *
 *   ClutAnimation glow;
 *   glow.initialize("texture", false, false);
 *   ClutAnimation_setClip(&glow, clips);
 *   ClutAnimation_update(&glow);               once in each frame
 *
 * There are two color tables: one is drawn while the other one is filled. The owner gives the model the texture that belongs to the
 * new one, slots[current].texture, in place of source.
 */

/* A line of the list: a texture, and options as those of a motion: "LABEL:options". */
struct ClutClip {
    const char *texture;
    const char *options;
};

/* The options, read from their text by AnimOptions_parse. */
struct ClutOptions {
    enum Flag {
        BEGIN = 0x02,                   /* b: a loop begins here */
        END = 0x04,                     /* e: and ends here */
        JUMP_FORWARD = 0x40,            /* jf: goes on with the clip with the label, further down in the list */
        JUMP_BACK = 0x80                /* jb: the same, further up */
    };

    s32 flags;                          /* 0x00: Flag and others */
    const char *startSignal;            /* 0x04 */
    const char *endSignal;              /* 0x08 */
    const char *jumpLabel;              /* 0x0C: ends with ':' */
    s32 loops;                          /* 0x10 */
    f32 time;                           /* 0x14: t: seconds */
    f32 position;                       /* 0x18 */
    f32 rate;                           /* 0x1C */
    f32 unknown_20;                     /* 0x20 */
};

/* A color table and the texture that uses it. */
struct ClutSlot {
    u32 *clut;                          /* both tables are one block of memory, which belongs to the first slot */
    s32 texture;                        /* its number, -1 for none */
};

struct ClutAnimation {
    ClutOptions options;                /* 0x04: of the present clip */
    const ClutClip *clip;               /* 0x28: 0 before the first one */
    ClutSlot slots[2];                  /* 0x2C */
    s32 current;                        /* 0x3C: the slot that is drawn */
    s32 source;                         /* 0x40: the texture of the model that is to change; -1: none */
    const void *from;                   /* 0x44: the colors of this clip */
    const void *to;                     /* 0x48: and of the next one */
    f32 timeLeft;                       /* 0x4C: seconds until the next clip */
    f32 share;                          /* 0x50: how much of `to` is in the colors, 0 to 1; only if it is manual */
    bool full;                          /* 0x54: 256 colors, otherwise 16 */
    bool manual;                        /* 0x55: does not run by itself: the owner sets share */
    bool ready;                         /* 0x56: initialize has been called */

    ClutAnimation();
    virtual ~ClutAnimation() throw();
    /* Takes the memory and makes the two textures "clutanim_...". name: the texture of the model. */
    void initialize(const char *name, bool full, bool manual);
};                                      /* 0x58 */

extern "C" {
/* Begins with a clip. The one behind it in the list has to be there, too. */
void ClutAnimation_setClip(ClutAnimation *self, const ClutClip *clip);
/* One frame: mixes the colors, and goes on to the next clip after the time of this one. */
void ClutAnimation_update(ClutAnimation *self);
}

#endif
