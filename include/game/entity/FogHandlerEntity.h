#ifndef GAME_ENTITY_FOGHANDLERENTITY_H
#define GAME_ENTITY_FOGHANDLERENTITY_H

#include "game/entity.h"

/* What query("Trigger") returns: a switch with its own table. */
struct FogHandlerEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 value;              /* 0 at first; FogHandlerEntity_update blends by it */
    bool next;              /* preDraw copies it to on */
};

/* A setting of the fog; an "iFogParamHolder" finds it by its name. func_005D9B64 sets the default values. */
struct FogHandlerEntityFog {
    simd::Octaword name;
    f32 f20, f24, f28;      /* 0.5 by default */
    f32 f2C, f30;           /* 36 and 150 */
    f32 f34, f38;           /* 0.3 and 1 */
};

/* What the object is made from. 0x2D0 bytes. */
struct FogHandlerEntitySettings {
    simd::Octaword name;
    simd::Octaword parts[16];       /* 0x020: update tells the things with these names whether the trigger is off; ends with an empty name */
    simd::Octaword firstTrigger;    /* 0x220: the fog blends from the first to the second by the higher value of both */
    simd::Octaword firstFog;        /* 0x240 */
    simd::Octaword secondTrigger;   /* 0x260 */
    simd::Octaword secondFog;       /* 0x280 */
    simd::Octaword clearFog;        /* 0x2A0: after the message "clear" */
    f32 clearTime;                  /* 0x2C0: how long the change to clearFog takes */
    u8 pad2C4[0x2D0 - 0x2C4];
};

/* Changes the fog of the stage as two triggers say. 0x3B0 bytes. */
struct FogHandlerEntity : Entity {
    FogHandlerEntityTrigger trigger;    /* 0x58 */
    FogHandlerEntitySettings settings;  /* 0x70 */
    s32 partCount;                      /* 0x340: names in settings.parts */
    bool started;                       /* 0x344 */
    s32 messages[2];                    /* 0x348: query("MessagePipe") */
    bool cleared;                       /* 0x350 */
    FogHandlerEntityFog fog;            /* 0x360: the last one before cleared */
    f32 clearTime;                      /* 0x3A0: since cleared */

    FogHandlerEntity();
    virtual ~FogHandlerEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
};

#endif
