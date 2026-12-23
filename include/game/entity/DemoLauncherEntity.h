#ifndef GAME_ENTITY_DEMOLAUNCHERENTITY_H
#define GAME_ENTITY_DEMOLAUNCHERENTITY_H

#include "game/entity.h"

struct EntityStateMachine;

/* matching device: 64-bit members give the doubleword structure copy. */
struct DemoLauncherSettings {
    u64 kind[4];
    simd::Octaword name;
    u64 values[94];
};

struct DemoLauncherEntry {
    u128 a, b, c, d, e, f, g;
};

/* Starts a demo. It notes who touches it, and other objects can switch it with its trigger. */
struct DemoLauncherEntity : Entity {
    const void *triggerMethods;     /* 0x58: the part that query gives out as "Trigger" */
    bool triggered;                 /* 0x5C */
    s32 triggerOn, triggerOff, triggerTicks; /* 0x60 */
    bool triggerNext;               /* 0x6C: what triggered becomes in the next preDraw */
    bool f6D;
    u8 pad6E[2];
    bool f70;
    u8 pad71[0xF];
    DemoLauncherSettings settings;  /* 0x80 */
    s32 f3B0;
    u8 pad3B4[0xC];
    DemoLauncherEntry entry;        /* 0x3C0 */
    bool touched;                   /* 0x430 */
    EntityStateMachine *states;     /* 0x434 */
    Entity *toucher;                /* 0x438 */
    s32 toucherShape;               /* 0x43C */
    bool hasName;                   /* 0x440 */
    s32 f444;
    s32 f448, f44C, f450, f454;
    u8 pad458[8];
    u8 demo[0x450];                 /* 0x460 */

    DemoLauncherEntity(const DemoLauncherSettings &settings);
    virtual ~DemoLauncherEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void update();
};                                  /* 0x8B0 */

#endif
