#ifndef GAME_ENTITY_MGSHOSTAGEENTITY_H
#define GAME_ENTITY_MGSHOSTAGEENTITY_H

#include "game/entity.h"

typedef struct MGSHostageEffect {
    SimdVector matrix[4];
    s16 id, generation;         /* 0x40 */
    s32 kind;                   /* 0x44: which effect it is */
} MGSHostageEffect;

/* A hostage that is freed when the player comes near. Size 0x120. */
#ifdef __cplusplus
struct MGSHostageEntity : Entity {
#else
typedef struct MGSHostageEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    MGSHostageEffect effect;    /* 0x60: follows a bone of the model */
    SimdOctaword freedMotion;   /* 0xB0: played when the player comes near */
    SimdVector vectorD0;        /* 0xD0 */
    SimdVector exit;            /* 0xE0: the freed hostage is removed when this point is out of view */
    SimdVector start;           /* 0xF0 */
    SimdVector vector100;       /* 0x100 */
    f32 leaveDistance;          /* 0x110: squared distance to the player from which it may be removed */
    void *model;                /* 0x114 */
    s32 flags;                  /* 0x118: 1 = freed */
    s32 index;                  /* 0x11C: its bit in the saved mask */
#ifdef __cplusplus

    MGSHostageEntity();
    virtual ~MGSHostageEntity() throw();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} MGSHostageEntity;
#endif

#endif
