#ifndef GAME_CAMERA_PAD_H
#define GAME_CAMERA_PAD_H

/*
 * The two controllers, as the game reads them once in each frame. The second one belongs to the people who tested the game:
 * it moves the debug camera and switches between the cameras.
 */

#include "common.h"

enum PadButton {
    PAD_TRIANGLE = 0x40,
    PAD_CROSS = 0x80,
    PAD_SQUARE = 0x100,
    PAD_CIRCLE = 0x200,
    PAD_L1 = 0x400,
    PAD_L2 = 0x800,
    PAD_L3 = 0x1000,
    PAD_R1 = 0x2000,
    PAD_R2 = 0x4000,
    PAD_R3 = 0x8000
};

struct PadButtons {
    u32 held;                   /* 0x00: PadButton */
    u32 pressed;                /* 0x04: only the buttons that went down in this frame */

    bool isHeld(u32 mask) const { return (held & mask) != 0; }
};

struct PadInput {
    PadButtons buttons;         /* 0x00 */
    f32 leftX, leftY;           /* 0x08: the sticks, -1 to 1 */
    f32 rightX, rightY;         /* 0x10 */
};

struct PadInputs {
    PadInput first, second;
};

extern "C" PadInputs pads_states;

#endif
