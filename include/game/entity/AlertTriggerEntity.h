#ifndef GAME_ENTITY_ALERTTRIGGERENTITY_H
#define GAME_ENTITY_ALERTTRIGGERENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* A switch that is on while mgsStage_getAlertState gives 2 or 3. 0xA0 bytes. */
#ifdef __cplusplus
struct AlertTriggerEntity : Entity {
#else
typedef struct AlertTriggerEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SimdOctaword triggerName;           /* 0x60 */
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x80 */
#else
    u8 trigger[0x18];
#endif
    u8 pad98[0xA0 - 0x98];
#ifdef __cplusplus

    AlertTriggerEntity();
    virtual ~AlertTriggerEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
};
#else
} AlertTriggerEntity;
#endif

#endif
