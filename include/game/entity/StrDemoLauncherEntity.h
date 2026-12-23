#ifndef GAME_ENTITY_STRDEMOLAUNCHERENTITY_H
#define GAME_ENTITY_STRDEMOLAUNCHERENTITY_H

#include "game/entity.h"

/* Plays a demo when its trigger is on. */
struct StrDemoLauncherEntity : Entity {
    u8 pad58[8];
    const void *demoMethods;        /* 0x60: the demo */
    u8 pad64[0x1C];
    simd::Octaword demoName;        /* 0x80 */
    void *fA0;
    u8 padA4[0xC];
    simd::Octaword streamName;      /* 0xB0: the name it was made with and an ending */
    bool stopped;                   /* 0xD0 */
    const void *triggerMethods;     /* 0xD4: the part that query gives out as "Trigger" */
    u8 triggered;                   /* 0xD8 */
    s32 triggerOn, triggerOff, triggerTicks; /* 0xDC */
    bool triggerNext;               /* 0xE8: what triggered becomes in the next preDraw */
    u8 padE9[7];

    StrDemoLauncherEntity(const char *name);
    virtual ~StrDemoLauncherEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
};                                  /* 0xF0 */

#endif
