#ifndef GAME_ENTITY_MGSHOSTAGEENTITY_H
#define GAME_ENTITY_MGSHOSTAGEENTITY_H

#include "game/entity.h"

struct MGSHostageEffect {
    simd::Vector matrix[4];
    s16 id, generation;         /* 0x40 */
    s32 kind;                   /* 0x44: which effect it is */
};

/* A hostage that is freed when the player comes near. Size 0x120. */
struct MGSHostageEntity : Entity {
    u8 pad58[8];
    MGSHostageEffect effect;    /* 0x60: follows a bone of the model */
    simd::Octaword freedMotion; /* 0xB0: played when the player comes near */
    simd::Vector vectorD0;      /* 0xD0 */
    simd::Vector exit;          /* 0xE0: the freed hostage is removed when this point is out of view */
    simd::Vector start;         /* 0xF0 */
    simd::Vector vector100;     /* 0x100 */
    f32 leaveDistance;          /* 0x110: squared distance to the player from which it may be removed */
    void *model;                /* 0x114 */
    s32 flags;                  /* 0x118: 1 = freed */
    s32 index;                  /* 0x11C: its bit in the saved mask */

    MGSHostageEntity();
    virtual ~MGSHostageEntity() throw();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};

#endif
