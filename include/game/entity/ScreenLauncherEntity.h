#ifndef GAME_ENTITY_SCREENLAUNCHERENTITY_H
#define GAME_ENTITY_SCREENLAUNCHERENTITY_H

#include "game/entity.h"

/* What query("Trigger") returns: a switch with its own table. */
struct ScreenLauncherEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    s32 f10;
    bool next;              /* preDraw copies it to on */
};

struct ScreenLauncherEntity;

/* The screen it opens. */
struct ScreenLauncherEntityHolder {
    const void *vtable;
    ScreenLauncherEntity *owner;
    void *screen;
    bool f0C, f0D;
};

/* Opens a screen when the trigger of another object is on. */
struct ScreenLauncherEntity : Entity {
    u8 pad58[8];
    ScreenLauncherEntityHolder holder;  /* 0x060 */
    u8 pad70[0x10];
    simd::Octaword f080;
    u8 f0A0[0x10];
    simd::Octaword triggerName;         /* 0x0B0: the object whose trigger opens the screen */
    simd::Octaword f0D0;
    void *triggerEntity[2];             /* 0x0F0: handle of that object */
    bool opened;                        /* 0x0F8: until that trigger is off again */
    ScreenLauncherEntityTrigger trigger; /* 0x0FC */

    ScreenLauncherEntity();
    virtual ~ScreenLauncherEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
};                                      /* 0x120 */

#endif
