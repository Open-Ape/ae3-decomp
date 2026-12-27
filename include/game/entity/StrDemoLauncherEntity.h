#ifndef GAME_ENTITY_STRDEMOLAUNCHERENTITY_H
#define GAME_ENTITY_STRDEMOLAUNCHERENTITY_H

#include "game/entity.h"

/* Plays a demo when its trigger is on. */
#ifdef __cplusplus
struct StrDemoLauncherEntity : Entity {
#else
typedef struct StrDemoLauncherEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    const void *demoMethods;        /* 0x60: the demo */
    u8 pad64[0x80 - 0x64];
    SimdOctaword demoName;          /* 0x80 */
    void *fA0;
    u8 padA4[0xB0 - 0xA4];
    SimdOctaword streamName;        /* 0xB0: the name it was made with and an ending */
    b8 stopped;                     /* 0xD0 */
    const void *triggerMethods;     /* 0xD4: the part that query gives out as "Trigger" */
    u8 triggered;                   /* 0xD8 */
    s32 triggerOn, triggerOff, triggerTicks; /* 0xDC */
    b8 triggerNext;                 /* 0xE8: what triggered becomes in the next preDraw */
    u8 padE9[0xF0 - 0xE9];
#ifdef __cplusplus

    StrDemoLauncherEntity(const char *name);
    virtual ~StrDemoLauncherEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
};
#else
} StrDemoLauncherEntity;
#endif
                                 /* 0xF0 */

#endif
