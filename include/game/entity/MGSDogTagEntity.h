#ifndef GAME_ENTITY_MGSDOGTAGENTITY_H
#define GAME_ENTITY_MGSDOGTAGENTITY_H

#include "game/entity.h"

/* A dog tag that jumps out, lands, and is taken when the player comes near. Size 0xC0. */
#ifdef __cplusplus
struct MGSDogTagEntity : Entity {
#else
typedef struct MGSDogTagEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SimdVector place;           /* 0x60 */
    SimdVector ground;          /* 0x70: where it lands */
    SimdVector offset;          /* 0x80: rises after the landing */
    SimdVector rotation;        /* 0x90: angles */
    SimdVector velocity;        /* 0xA0: per frame */
    void *model;                /* 0xB0 */
    s32 number;                 /* 0xB4: which dog tag it is */
    s32 flags;                  /* 0xB8: 1 = touched the ground, 2 = lies still and can be taken, 4 = risen, turns */
    u8 padBC[0xC0 - 0xBC];
#ifdef __cplusplus

    MGSDogTagEntity();
    virtual ~MGSDogTagEntity() throw();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} MGSDogTagEntity;
#endif

#endif
