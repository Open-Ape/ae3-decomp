#ifndef GAME_ENTITY_DEMOLAUNCHERENTITY_H
#define GAME_ENTITY_DEMOLAUNCHERENTITY_H

#include "game/entity.h"

struct EntityStateMachine;

/* matching device: 64-bit members give the doubleword structure copy. */
typedef struct DemoLauncherSettings {
    u64 kind[4];
    SimdOctaword name;
    u64 values[94];
} DemoLauncherSettings;

typedef struct DemoLauncherEntry {
    u128 a, b, c, d, e, f, g;
} DemoLauncherEntry;

/* Starts a demo. It notes who touches it, and other objects can switch it with its trigger. */
#ifdef __cplusplus
struct DemoLauncherEntity : Entity {
#else
typedef struct DemoLauncherEntity {
    ENTITY_FIELDS
#endif
    const void *triggerMethods;     /* 0x58: the part that query gives out as "Trigger" */
    b8 triggered;                   /* 0x5C */
    u8 pad5D[0x60 - 0x5D];
    s32 triggerOn, triggerOff, triggerTicks; /* 0x60 */
    b8 triggerNext;                 /* 0x6C: what triggered becomes in the next preDraw */
    b8 f6D;
    u8 pad6E[0x70 - 0x6E];
    b8 f70;
    u8 pad71[0x80 - 0x71];
    DemoLauncherSettings settings;  /* 0x80 */
    s32 f3B0;
    u8 pad3B4[0x3C0 - 0x3B4];
    DemoLauncherEntry entry;        /* 0x3C0 */
    b8 touched;                     /* 0x430 */
    struct EntityStateMachine *states;     /* 0x434 */
    Entity *toucher;                /* 0x438 */
    s32 toucherShape;               /* 0x43C */
    b8 hasName;                     /* 0x440 */
    s32 f444;
    s32 f448, f44C, f450, f454;
    u8 pad458[0x460 - 0x458];
    u8 demo[0x450];                 /* 0x460 */
#ifdef __cplusplus

    DemoLauncherEntity(const DemoLauncherSettings &settings);
    virtual ~DemoLauncherEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void update();
};
#else
} DemoLauncherEntity;
#endif
                                 /* 0x8B0 */

#endif
