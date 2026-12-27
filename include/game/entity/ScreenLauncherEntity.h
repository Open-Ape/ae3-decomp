#ifndef GAME_ENTITY_SCREENLAUNCHERENTITY_H
#define GAME_ENTITY_SCREENLAUNCHERENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

struct ScreenLauncherEntity;

/* The screen it opens. */
typedef struct ScreenLauncherEntityHolder {
    const void *vtable;
    struct ScreenLauncherEntity *owner;
    void *screen;
    b8 f0C, f0D;
} ScreenLauncherEntityHolder;

/* Opens a screen when the trigger of another object is on. */
#ifdef __cplusplus
struct ScreenLauncherEntity : Entity {
#else
typedef struct ScreenLauncherEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    ScreenLauncherEntityHolder holder;  /* 0x060 */
    u8 pad70[0x80 - 0x70];
    SimdOctaword f080;
    u8 f0A0[0x10];
    SimdOctaword triggerName;           /* 0x0B0: the object whose trigger opens the screen */
    SimdOctaword f0D0;
    void *triggerEntity[2];             /* 0x0F0: handle of that object */
    b8 opened;                          /* 0x0F8: until that trigger is off again */
#ifdef __cplusplus
    TriggerPart trigger;                 /* 0x0FC */
#else
    u8 trigger[0x18];
#endif
    u8 pad114[0x120 - 0x114];
#ifdef __cplusplus

    ScreenLauncherEntity();
    virtual ~ScreenLauncherEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
};
#else
} ScreenLauncherEntity;
#endif
                                     /* 0x120 */

#endif
