#ifndef GAME_ENTITY_CONTROLTOWERENTITY_H
#define GAME_ENTITY_CONTROLTOWERENTITY_H

#include "game/entity.h"

/* The one object that knows all SaruCar2Entity; the first car makes it (D_006999C0). */
#ifdef __cplusplus
struct ControlTowerEntity : Entity {
#else
typedef struct ControlTowerEntity {
    ENTITY_FIELDS
#endif
    Entity **begin, **end, **limit;     /* 0x58: vector of the cars */
    s32 frames;                         /* 0x64 */
    Entity *f68;                        /* the object "vehicle", looked up in the first frame */
    u8 pad6C[0x70 - 0x6C];
    SimdVector playerPosition;          /* 0x70 */
    SimdVector playerMovement;           /* 0x80: of this frame */
#ifdef __cplusplus

    ControlTowerEntity();
    virtual ~ControlTowerEntity() throw();
    virtual void update();
};
#else
} ControlTowerEntity;
#endif

#endif
