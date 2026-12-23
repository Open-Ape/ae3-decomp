#ifndef GAME_ENTITY_FOGSELECTORENTITY_H
#define GAME_ENTITY_FOGSELECTORENTITY_H

#include "game/entity.h"

/* A setting of the fog. func_005D9B64 sets the default values. */
struct FogSelectorEntityFog {
    simd::Octaword name;
    f32 f20, f24, f28;      /* 0.5 by default */
    f32 f2C, f30;           /* 36 and 150 */
    f32 f34, f38;           /* 0.3 and 1 */
};

/* A fog and the object whose "Trigger" selects it. */
struct FogSelectorEntityEntry {
    simd::Octaword trigger;
    FogSelectorEntityFog fog;
};

/* Selects the fog of the stage: the one whose trigger is on, else the first. 0xC0 bytes. */
struct FogSelectorEntity : Entity {
    bool started;                       /* 0x58 */
    FogSelectorEntityEntry **entries, **entriesEnd, **entriesLimit; /* 0x5C: "trigger_%d" and "fog_param_%d" of the configuration */
    s32 step;                           /* 0x68: 1 while the trigger of current is on */
    FogSelectorEntityEntry *current;    /* 0x6C */
    FogSelectorEntityFog fog;           /* 0x70: comes one percent nearer to the selected one in each frame */
    bool valid;                         /* 0xB0: fog is set */

    FogSelectorEntity();
    virtual ~FogSelectorEntity() throw();
    virtual void update();
};

#endif
