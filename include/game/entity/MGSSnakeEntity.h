#ifndef GAME_ENTITY_MGSSNAKEENTITY_H
#define GAME_ENTITY_MGSSNAKEENTITY_H

#include "game/entity.h"

/* Snake as a figure of the stage: it reacts to hits with a motion and moves the player out of its place. Size 0x90. */
struct MGSSnakeEntity : Entity {
    u8 pad58[8];
    simd::Vector place;         /* 0x60 */
    simd::Vector direction;     /* 0x70 */
    void *model;                /* 0x80 */
    s32 i84;
    f32 reactionTime;           /* 0x88: of the motion after a hit; it cannot be hit again before the end */

    MGSSnakeEntity();
    virtual ~MGSSnakeEntity() throw();
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};

#endif
