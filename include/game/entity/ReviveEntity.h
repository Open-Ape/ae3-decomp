#ifndef GAME_ENTITY_REVIVEENTITY_H
#define GAME_ENTITY_REVIVEENTITY_H

#include "game/entity.h"

/* What the object is made from. */
typedef struct ReviveEntitySettings {
    SimdOctaword f000;
    SimdOctaword name;            /* 0x020 */
} ReviveEntitySettings;

/* Holds boxes of the stage. When the player touches one, its name becomes the "player_spawn_tag". */
#ifdef __cplusplus
struct ReviveEntity : Entity {
#else
typedef struct ReviveEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    ReviveEntitySettings settings;  /* 0x60 */
    void *fA0;                      /* query("iReviveEntity") */
    void **begin, **end, **limit;   /* 0xA4: vector of groups, each with its own vector of boxes */
#ifdef __cplusplus

    ReviveEntity();
    virtual ~ReviveEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};
#else
} ReviveEntity;
#endif

#endif
