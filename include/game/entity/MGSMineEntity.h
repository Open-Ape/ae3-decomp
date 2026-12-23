#ifndef GAME_ENTITY_MGSMINEENTITY_H
#define GAME_ENTITY_MGSMINEENTITY_H

#include "game/entity/MGSBombEntity.h"

/* A mine that explodes when the player comes near or when it is hit. Size 0x90. */
struct MGSMineEntity : Entity {
    u8 pad58[8];
    simd::Vector place;         /* 0x60 */
    s64 serial;                 /* 0x70 */
    MGSBombRecord *record;      /* 0x78 */
    void *model;                /* 0x7C */
    f32 timer;                  /* 0x80: it explodes when this is below 0 */
    s32 flags;                  /* 0x84: 1 = triggered, the timer runs */

    MGSMineEntity();
    virtual ~MGSMineEntity() throw();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};

#endif
