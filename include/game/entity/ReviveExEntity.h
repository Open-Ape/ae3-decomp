#ifndef GAME_ENTITY_REVIVEEXENTITY_H
#define GAME_ENTITY_REVIVEEXENTITY_H

#include "game/entity.h"

/* What the object is made from. */
struct ReviveExEntitySettings {
    simd::Octaword f000;
    simd::Octaword name;            /* 0x020 */
};

/* Holds an "enemy_manager" and passes on to it which of its shapes the player touches. */
struct ReviveExEntity : Entity {
    u8 pad58[0x60 - 0x58];
    ReviveExEntitySettings settings;    /* 0x60 */
    s32 enemyManager;                   /* 0xA0: query("enemy_manager") */
    s32 updates;                        /* 0xA4 */
    s32 frames;                         /* 0xA8: counts preDraw */

    ReviveExEntity();
    virtual ~ReviveExEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void update();
};

#endif
