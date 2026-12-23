#ifndef GAME_ENTITY_MGSGRENADEENTITY_H
#define GAME_ENTITY_MGSGRENADEENTITY_H

#include "game/entity/MGSBombEntity.h"

/* A thrown grenade: it flies, bounces, and explodes after a time or when it meets an object. Size 0xC0. */
struct MGSGrenadeEntity : Entity {
    u8 pad58[8];
    simd::Vector next;          /* 0x60: where it moves in this frame */
    simd::Vector current;       /* 0x70: where it is drawn */
    simd::Vector rotation;      /* 0x80: quaternion */
    simd::Vector velocity;      /* 0x90: per frame */
    s64 serial;                 /* 0xA0 */
    MGSBombRecord *record;      /* 0xA8 */
    void *model;                /* 0xAC */
    f32 timer;                  /* 0xB0: it explodes when this is below 0 */
    s32 flags;                  /* 0xB4: 1 = it lies still */
    Entity *owner;              /* 0xB8: not hit by it in flight */

    MGSGrenadeEntity();
    virtual ~MGSGrenadeEntity() throw();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};

#endif
