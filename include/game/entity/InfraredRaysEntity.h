#ifndef GAME_ENTITY_INFRAREDRAYSENTITY_H
#define GAME_ENTITY_INFRAREDRAYSENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* The virtual table is in the data of the game. */
#pragma interface

/* What the object is made from. 0x100 bytes. */
typedef struct InfraredRaysEntitySettings {
    SimdOctaword name;
    SimdOctaword model;                       /* 0x20: 60 units long, stretched to the length of the beam */
    SimdOctaword f40;
    SimdOctaword firstObject, secondObject;   /* 0x60: objects at the ends, or empty */
    SimdOctaword firstPoint, secondPoint;     /* 0xA0: transforms at the ends where there is no object */
    SimdOctaword effect;                      /* 0xE0: "damage2player" hurts who touches it */
} InfraredRaysEntitySettings;

/* A beam between two points that reports or hurts the player who touches it. 0x1B0 bytes. */
#ifdef __cplusplus
struct InfraredRaysEntity : Entity {
#else
typedef struct InfraredRaysEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    InfraredRaysEntitySettings settings;        /* 0x60 */
    b8 started;                                 /* 0x160 */
    Entity *first, *second;                     /* 0x164: settings.firstObject and secondObject, or 0 */
    void **models, **modelsEnd, **modelsLimit;  /* 0x16C */
    void **parts, **partsEnd, **partsLimit;     /* 0x178 */
    void *model;                                /* 0x184: the beam */
    f32 time;                                   /* 0x188 */
    f32 touchTime;                              /* 0x18C: since the last touch */
#ifdef __cplusplus
    TriggerPart trigger;                        /* 0x190: on while something touches the beam */
#else
    u8 trigger[0x18];
#endif
    s32 messages[2];                            /* 0x1A8: query("MessagePipe") */
#ifdef __cplusplus

    InfraredRaysEntity();
    virtual ~InfraredRaysEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void update();
};
#else
} InfraredRaysEntity;
#endif

#endif
