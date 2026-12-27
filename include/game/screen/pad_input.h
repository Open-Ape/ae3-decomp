#ifndef GAME_SCREEN_PAD_INPUT_H
#define GAME_SCREEN_PAD_INPUT_H

#include "common.h"

/*
 * What the two controllers do in this frame. pads_update fills pads_states once per frame, from the controllers or from a
 * recording. The order of the bits is the game's own (table pads_buttonNumbers), not that of the controller library.
 */
enum PadButton {
    PAD_SELECT = 0x0001,
    PAD_START = 0x0002,
    PAD_UP = 0x0004,
    PAD_DOWN = 0x0008,
    PAD_LEFT = 0x0010,
    PAD_RIGHT = 0x0020,
    PAD_TRIANGLE = 0x0040,
    PAD_CROSS = 0x0080,
    PAD_SQUARE = 0x0100,
    PAD_CIRCLE = 0x0200,
    PAD_L1 = 0x0400,
    PAD_L2 = 0x0800,
    PAD_L3 = 0x1000,
    PAD_R1 = 0x2000,
    PAD_R2 = 0x4000,
    PAD_R3 = 0x8000
};

/* A stick: -1.0 to 1.0, right and down are positive. Exactly 0 near the middle. */
typedef struct PadStick {
    f32 x, y;
} PadStick;

typedef struct PadInput {
    u32 held;               /* 0x00: PadButton bits of the buttons that are down */
    u32 pressed;            /* 0x04: those of them that were not down one frame ago */
    PadStick left;          /* 0x08 */
    PadStick right;         /* 0x10 */
} PadInput;

/* sizeof is 0x18. */

#endif
