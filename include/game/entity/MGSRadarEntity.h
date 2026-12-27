#ifndef GAME_ENTITY_MGSRADARENTITY_H
#define GAME_ENTITY_MGSRADARENTITY_H

#include "game/entity.h"

typedef struct MGSRadarTexture {
    s16 id, pad;
} MGSRadarTexture;

/* A textured square as the 2D list expects it. */
typedef struct MGSRadarQuad {
    u8 type, blend;
    s16 texture;
    struct {
        u32 xy, uv, color;
    } v[4];
} MGSRadarQuad;

/* The radar in the corner of the screen. Size 0x130. */
#ifdef __cplusplus
struct MGSRadarEntity : Entity {
#else
typedef struct MGSRadarEntity {
    ENTITY_FIELDS
#endif
    MGSRadarQuad dial;          /* 0x58 */
    MGSRadarQuad shade;         /* 0x8C */
    MGSRadarQuad mark;          /* 0xC0: the player, turns with its direction */
    SimdVector *playerPosition;    /* 0xF4 */
    SimdVector *playerDirection;   /* 0xF8 */
    s32 darkness;               /* 0xFC: up to 0x80, then only noise is shown */
    s32 x, y;                   /* 0x100: middle on the screen */
    s32 radius;                 /* 0x108: on the screen */
    f32 range;                  /* 0x10C: in the stage */
    f32 f110, f114;
    s32 time;                   /* 0x118: frames */
    MGSRadarTexture frame;      /* 0x11C */
    MGSRadarTexture dot;        /* 0x120 */
    MGSRadarTexture textures[2]; /* 0x124 */
    MGSRadarTexture noise;      /* 0x12C */
#ifdef __cplusplus

    MGSRadarEntity();
    virtual ~MGSRadarEntity() throw();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} MGSRadarEntity;
#endif

#endif
