#ifndef GAME_ENTITY_REVIVEENTITY_H
#define GAME_ENTITY_REVIVEENTITY_H

#include "game/entity.h"

/* What the object is made from. */
struct ReviveEntitySettings {
    simd::Octaword f000;
    simd::Octaword name;            /* 0x020 */
};

/* Holds boxes of the stage. When the player touches one, its name becomes the "player_spawn_tag". */
struct ReviveEntity : Entity {
    u8 pad58[0x60 - 0x58];
    ReviveEntitySettings settings;  /* 0x60 */
    void *fA0;                      /* query("iReviveEntity") */
    void **begin, **end, **limit;   /* 0xA4: vector of groups, each with its own vector of boxes */

    ReviveEntity();
    virtual ~ReviveEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};

#endif
