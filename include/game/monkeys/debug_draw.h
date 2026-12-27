#ifndef GAME_MONKEYS_DEBUG_DRAW_H
#define GAME_MONKEYS_DEBUG_DRAW_H

#include "common.h"

/* Draws the debug display. It is made when it is used for the first time. */
struct DebugDraw;
extern "C" {
void DbgDraw_construct(DebugDraw *self);    /* its constructor */
void DbgDraw_addMarker(DebugDraw *self, u128 centre, u128 colour, f32 radius);      /* a sphere */
void DbgDraw_addLine(DebugDraw *self, u128 from, u128 fromColour, u128 to, u128 toColour);    /* a line */
}
struct DebugDraw {
    u8 data[0x10];
    DebugDraw() { DbgDraw_construct(this); }
};
inline DebugDraw &getDebugDraw()
{
    static DebugDraw draw;
    return draw;
}

#endif
