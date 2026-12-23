#ifndef GAME_ENTITY_MGSDOGTAGENTITY_H
#define GAME_ENTITY_MGSDOGTAGENTITY_H

#include "game/entity.h"

/* A dog tag that jumps out, lands, and is taken when the player comes near. Size 0xC0. */
struct MGSDogTagEntity : Entity {
    u8 pad58[8];
    simd::Vector place;         /* 0x60 */
    simd::Vector ground;        /* 0x70: where it lands */
    simd::Vector offset;        /* 0x80: rises after the landing */
    simd::Vector rotation;      /* 0x90: angles */
    simd::Vector velocity;      /* 0xA0: per frame */
    void *model;                /* 0xB0 */
    s32 number;                 /* 0xB4: which dog tag it is */
    s32 flags;                  /* 0xB8: 1 = touched the ground, 2 = lies still and can be taken, 4 = risen, turns */

    MGSDogTagEntity();
    virtual ~MGSDogTagEntity() throw();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};

#endif
