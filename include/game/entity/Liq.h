#ifndef GAME_ENTITY_LIQ_H
#define GAME_ENTITY_LIQ_H

#include "game/entity.h"

struct LiqPoint {
    f32 x, y;
};

/* A grid of points, drawn only with the debug display. 0xB0 bytes. */
struct Liq : Entity {
    u8 pad58[0x60 - 0x58];
    simd::Octaword gridName;    /* 0x60 */
    s32 width, height;          /* 0x80: number of points, "nx_pts" and "nz_pts" of the configuration */
    f32 spacing;                /* 0x88: "len_pts" */
    LiqPoint *first, *second;   /* 0x8C: "liq0" and "liq1" */
    s32 frames;                 /* 0x94 */
    simd::Vector origin;        /* 0xA0 */

    Liq();
    virtual ~Liq() throw();
    virtual void preDraw();
    virtual void update();
};

#endif
