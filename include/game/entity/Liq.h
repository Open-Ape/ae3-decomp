#ifndef GAME_ENTITY_LIQ_H
#define GAME_ENTITY_LIQ_H

#include "game/entity.h"

typedef struct LiqPoint {
    f32 x, y;
} LiqPoint;

/* A grid of points, drawn only with the debug display. 0xB0 bytes. */
#ifdef __cplusplus
struct Liq : Entity {
#else
typedef struct Liq {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SimdOctaword gridName;      /* 0x60 */
    s32 width, height;          /* 0x80: number of points, "nx_pts" and "nz_pts" of the configuration */
    f32 spacing;                /* 0x88: "len_pts" */
    LiqPoint *first, *second;   /* 0x8C: "liq0" and "liq1" */
    s32 frames;                 /* 0x94 */
    u8 pad98[0xA0 - 0x98];
    SimdVector origin;          /* 0xA0 */
#ifdef __cplusplus

    Liq();
    virtual ~Liq() throw();
    virtual void preDraw();
    virtual void update();
};
#else
} Liq;
#endif

#endif
