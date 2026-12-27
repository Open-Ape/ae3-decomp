#ifndef GAME_ENTITY_REVIVEEXENTITY_H
#define GAME_ENTITY_REVIVEEXENTITY_H

#include "game/entity.h"

/* What the object is made from. */
typedef struct ReviveExEntitySettings {
    SimdOctaword f000;
    SimdOctaword name;            /* 0x020 */
} ReviveExEntitySettings;

/* Holds an "enemy_manager" and passes on to it which of its shapes the player touches. */
#ifdef __cplusplus
struct ReviveExEntity : Entity {
#else
typedef struct ReviveExEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    ReviveExEntitySettings settings;    /* 0x60 */
    s32 enemyManager;                   /* 0xA0: query("enemy_manager") */
    s32 updates;                        /* 0xA4 */
    s32 frames;                         /* 0xA8: counts preDraw */
    u8 padAC[0xB0 - 0xAC];
#ifdef __cplusplus

    ReviveExEntity();
    virtual ~ReviveExEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void update();
};
#else
} ReviveExEntity;
#endif

#endif
