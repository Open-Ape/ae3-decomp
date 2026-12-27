#ifndef GAME_ENTITY_FOGHANDLERENTITY_H
#define GAME_ENTITY_FOGHANDLERENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* A setting of the fog; an "iFogParamHolder" finds it by its name. FogParam_construct sets the default values. */
typedef struct FogHandlerEntityFog {
    SimdOctaword name;
    f32 f20, f24, f28;      /* 0.5 by default */
    f32 f2C, f30;           /* 36 and 150 */
    f32 f34, f38;           /* 0.3 and 1 */
} FogHandlerEntityFog;

/* What the object is made from. 0x2D0 bytes. */
typedef struct FogHandlerEntitySettings {
    SimdOctaword name;
    SimdOctaword parts[16];       /* 0x020: update tells the things with these names whether the trigger is off; ends with an empty name */
    SimdOctaword firstTrigger;    /* 0x220: the fog blends from the first to the second by the higher value of both */
    SimdOctaword firstFog;        /* 0x240 */
    SimdOctaword secondTrigger;   /* 0x260 */
    SimdOctaword secondFog;       /* 0x280 */
    SimdOctaword clearFog;        /* 0x2A0: after the message "clear" */
    f32 clearTime;                  /* 0x2C0: how long the change to clearFog takes */
    u8 pad2C4[0x2D0 - 0x2C4];
} FogHandlerEntitySettings;

/* Changes the fog of the stage as two triggers say. 0x3B0 bytes. */
#ifdef __cplusplus
struct FogHandlerEntity : Entity {
#else
typedef struct FogHandlerEntity {
    ENTITY_FIELDS
#endif
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x58 */
#else
    u8 trigger[0x18];
#endif
    FogHandlerEntitySettings settings;  /* 0x70 */
    s32 partCount;                      /* 0x340: names in settings.parts */
    b8 started;                         /* 0x344 */
    s32 messages[2];                    /* 0x348: query("MessagePipe") */
    b8 cleared;                         /* 0x350 */
    u8 pad351[0x360 - 0x351];
    FogHandlerEntityFog fog;            /* 0x360: the last one before cleared */
    f32 clearTime;                      /* 0x3A0: since cleared */
    u8 pad3A4[0x3B0 - 0x3A4];
#ifdef __cplusplus

    FogHandlerEntity();
    virtual ~FogHandlerEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
};
#else
} FogHandlerEntity;
#endif

#endif
