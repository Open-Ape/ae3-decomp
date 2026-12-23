#ifndef GAME_ENTITY_CONTROLTOWERENTITY_H
#define GAME_ENTITY_CONTROLTOWERENTITY_H

#include "game/entity.h"

/* The one object that knows all SaruCar2Entity; the first car makes it (D_006999C0). */
struct ControlTowerEntity : Entity {
    Entity **begin, **end, **limit;     /* 0x58: vector of the cars */
    s32 frames;                         /* 0x64 */
    Entity *f68;                        /* the object "vehicle", looked up in the first frame */
    simd::Vector playerPosition;        /* 0x70 */
    simd::Vector playerMovement;         /* 0x80: of this frame */

    ControlTowerEntity();
    virtual ~ControlTowerEntity() throw();
    virtual void update();
};

#endif
