#ifndef GAME_ENTITY_MGSGENBOMBENTITY_H
#define GAME_ENTITY_MGSGENBOMBENTITY_H

#include "game/entity.h"

/* Throws a grenade again and again while the state of the alarm (func_002EB150) is 2. Size 0xA0. */
struct MGSGenBombEntity : Entity {
    u8 pad58[8];
    simd::Vector place;         /* 0x60 */
    simd::Vector direction;     /* 0x70 */
    f32 f80;
    f32 minimumSpeed;           /* 0x84 */
    f32 maximumSpeed;           /* 0x88 */
    f32 interval;               /* 0x8C: seconds between two grenades */
    f32 timer;                  /* 0x90 */

    MGSGenBombEntity();
    virtual ~MGSGenBombEntity() throw();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};

#endif
