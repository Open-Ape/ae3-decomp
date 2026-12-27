#ifndef GAME_GAME_STICK_INPUT_H
#define GAME_GAME_STICK_INPUT_H

/*
 * The sticks of the two controllers as the player and the vehicles use them: the direction also as one of the world (away from
 * the camera is forward), and how often a stick was thrown from one side to the other. The raw values and the buttons are
 * in PadInput (game/screen/pad_input.h).
 *
 * There are two StickInput, stickInputs. Each scene in which something is steered calls stickInputs_initialize when it begins,
 * stickInputs_update every frame and stickInputs_finish at its end.
 */

#include "game/types.h"

#ifdef __cplusplus

struct Stick {
    Stick() {}

    s32 controller;                 /* 0x00: 0 or 1, place in stickInputs */
    s32 side;                       /* 0x04: 0 the left stick, 1 the right one */
    bool pushed;                    /* 0x08: at least half of the way */
    bool pushedBefore;              /* 0x09: the same one frame ago */
    bool unknown_0A;                /* 0x0A: cleared here while the stick rests; not found where it becomes true */
    simd::Vector direction;         /* 0x10: x to the right, z towards the player; length 1, or 0 while the stick rests */
    simd::Vector directionBefore;   /* 0x20: the same one frame ago */
    simd::Vector worldDirection;    /* 0x30: the direction turned with the camera, along the ground, length 1 or 0 */
    simd::Vector turnDirection;     /* 0x40: where the stick pointed at its last turn; 0 while it rests */
    f32 length;                     /* 0x50: how far it is pushed: 0.0 to 1.0 */
    bool turned;                    /* 0x54: in this frame it points more than 90 degrees away from turnDirection */
    bool calm;                      /* 0x55: no turn for half a second */
    s32 turns;                      /* 0x58: how many turns came one soon after the other */
    s32 turnedRight;                /* 0x5C: 1 if the last turn went one way round, 0 for the other */
    f32 turnTime;                   /* 0x60: seconds until the turns are forgotten: 0.5 after each one */
    bool changed;                   /* 0x64: in this frame turnDirection is another one (a turn, the first push, letting go) */
    s32 changes;                    /* 0x68: how many of these came one soon after the other */
};                                  /* 0x70 */

/* The player's area knows the same class with a field for each value of the two sticks (game/player/player_body.h). */
struct StickInput {
    s32 controller;                 /* 0x00: 0 or 1, place in pads_states */
    Stick sticks[2];                /* 0x10: left, right */

    StickInput(s32 controller);
    StickInput() {}
};                                  /* 0xF0 */

/* Two buttons that count as pressed together if one follows the other within a few frames. */
struct ButtonPair {
    s32 controller;
    s32 first, second;              /* 0x04: the numbers of the bits of PadButton */
    s32 window;                     /* 0x0C: this many frames may lie between them */
    s32 framesLeft;                 /* 0x10: of the window; 0: nothing was pressed */
    bool together;                  /* 0x14: both were pressed; until the window has passed */
    u8 seen;                        /* 0x15: 1 the first button, 2 the second one */
};

/* How the player shakes off something that holds them. With a limit it is over when count + time reaches the limit: the
 * player can wait for it (30 for each second) or throw the sticks from side to side, which counts one each time. */
struct StruggleCounter {
    s32 limit;                      /* 0: no limit */
    s32 count;
    f32 time;                       /* in thirtieths of a second */
};

extern "C" {
extern StickInput stickInputs[2];

void stickInputs_initialize();
void stickInputs_finish();
void stickInputs_update();
void ButtonPair_update(ButtonPair *self);           /* every frame */
s32 StruggleCounter_update(StruggleCounter *self);  /* every frame; how many of the two sticks were thrown over, 0 to 2 */
}

#endif

#endif
