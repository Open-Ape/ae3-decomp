#ifndef GAME_ENTITY_MGSGENBOMBENTITY_H
#define GAME_ENTITY_MGSGENBOMBENTITY_H

#include "game/entity.h"

/* Throws a grenade again and again while the state of the alarm (mgsStage_getAlertState) is 2. Size 0xA0. */
#ifdef __cplusplus
struct MGSGenBombEntity : Entity {
#else
typedef struct MGSGenBombEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SimdVector place;           /* 0x60 */
    SimdVector direction;       /* 0x70 */
    f32 f80;
    f32 minimumSpeed;           /* 0x84 */
    f32 maximumSpeed;           /* 0x88 */
    f32 interval;               /* 0x8C: seconds between two grenades */
    f32 timer;                  /* 0x90 */
    u8 pad94[0xA0 - 0x94];
#ifdef __cplusplus

    MGSGenBombEntity();
    virtual ~MGSGenBombEntity() throw();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} MGSGenBombEntity;
#endif

#endif
