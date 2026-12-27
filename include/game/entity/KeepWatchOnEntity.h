#ifndef GAME_ENTITY_KEEPWATCHONENTITY_H
#define GAME_ENTITY_KEEPWATCHONENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* What the object is made from. 0x40 bytes. */
typedef struct KeepWatchOnEntitySettings {
    SimdOctaword name;
    SimdOctaword target;  /* 0x20: name of the object to watch */
} KeepWatchOnEntitySettings;

/* Watches another object: its trigger goes on when that one is dead or gone. 0xC0 bytes. */
#ifdef __cplusplus
struct KeepWatchOnEntity : Entity {
#else
typedef struct KeepWatchOnEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    KeepWatchOnEntitySettings settings; /* 0x60 */
#ifdef __cplusplus
    TriggerPart trigger;                /* 0xA0 */
#else
    u8 trigger[0x18];
#endif
    u8 padB8[0xC0 - 0xB8];
#ifdef __cplusplus

    KeepWatchOnEntity();
    virtual ~KeepWatchOnEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
};
#else
} KeepWatchOnEntity;
#endif

#endif
