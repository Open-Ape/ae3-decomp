#ifndef GAME_BOSSES_PAD_H
#define GAME_BOSSES_PAD_H

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "common.h"

/* The buttons of a controller as the game stores them: bit i is the button pads_buttonNumbers[i] of the library (Pad_readButtons). */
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

struct PadInput {
    u32 held;               /* PadButton bits that are down */
    u32 pressed;            /* the ones that went down in this frame */
    u32 stick[4];           /* four floats, -1.0 to 1.0 */
};

/* pads_states: both controllers in this frame */
struct PadInputs {
    PadInput first, second;
};

#endif
