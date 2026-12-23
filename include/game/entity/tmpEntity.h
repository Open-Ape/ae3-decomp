#ifndef GAME_ENTITY_TMPENTITY_H
#define GAME_ENTITY_TMPENTITY_H

#include "game/entity.h"

/* A box or ball that breaks into eight pieces when it is hit. It has no model, preDraw draws the bare shape. */
struct tmpEntity : Entity {
    u8 pad58[8];
    simd::Vector matrix[4];     /* 0x60: rotation and position */
    simd::Vector scale;         /* 0xA0 */
    s32 round;                  /* 0xB0: a ball */
    u8 padB4[0xC];

    tmpEntity(u128 position);
    virtual ~tmpEntity() throw();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void update();
};                              /* 0xC0 */

#endif
