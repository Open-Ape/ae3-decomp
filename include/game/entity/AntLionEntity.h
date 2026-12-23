#ifndef GAME_ENTITY_ANTLIONENTITY_H
#define GAME_ENTITY_ANTLIONENTITY_H

#include "game/entity.h"

/* A funnel in the sand that draws the player to its middle. */
struct AntLionEntity : Entity {
    u8 pad58[0xC0 - 0x58];
    f32 radius, height;     /* 0xC0 */
    f32 force;              /* 0xC8: pull per frame */
    u8 padCC[4];
    simd::Vector center;    /* 0xD0 */
    simd::Vector rotation;  /* 0xE0: quaternion */
    u8 padF0[0x140 - 0xF0];
    s32 frames;             /* 0x140 */
    f32 time;               /* 0x144 */

    AntLionEntity();
    virtual ~AntLionEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};

#endif
