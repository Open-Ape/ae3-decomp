#ifndef GAME_SYSTEM_PAD_INPUT_H
#define GAME_SYSTEM_PAD_INPUT_H

#include "common.h"

/*
 * What the two controllers do at the moment. pads_update writes it once for each picture. Everybody reads it as pads_states,
 * most only the first controller.
 *
 * The state comes from the controller or, while a recorded demo runs, from the recording; in the finished game nothing starts such
 * a demo. If no controller is there, no button is held and the sticks are in the middle. Menus mostly ask MenuKeys_get instead,
 * which repeats a direction that is held (menuKeys_update makes its state from this one).
 */

/* Bits of held and pressed. The table pads_buttonNumbers gives the number of each one in the controller library. */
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
    PAD_L3 = 0x1000,            /* the left stick pressed down */
    PAD_R1 = 0x2000,
    PAD_R2 = 0x4000,
    PAD_R3 = 0x8000
};

/* A stick: -1 to 1 in both directions, right and down are positive. Less than 0.375 from the middle counts as 0; from there
 * the values begin at 0 again. */
struct PadStick {
    f32 x, y;
};

struct PadInput {
    s32 held;                   /* 0x00: the buttons that are down */
    s32 pressed;                /* 0x04: those of them that were not down in the picture before */
    PadStick left;              /* 0x08 */
    PadStick right;             /* 0x10 */
};

struct PadInputs {
    PadInput first;             /* 0x00 */
    PadInput second;            /* 0x18 */
};

#endif
