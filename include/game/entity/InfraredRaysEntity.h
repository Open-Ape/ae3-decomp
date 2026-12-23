#ifndef GAME_ENTITY_INFRAREDRAYSENTITY_H
#define GAME_ENTITY_INFRAREDRAYSENTITY_H

#include "game/entity.h"

/* The virtual table is in the data of the game. */
#pragma interface

/* What query("Trigger") returns: a switch with its own table. */
struct InfraredRaysEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 value;              /* 0 at first; FogHandlerEntity_update blends by it */
    bool next;              /* preDraw copies it to on */
};

/* What the object is made from. 0x100 bytes. */
struct InfraredRaysEntitySettings {
    simd::Octaword name;
    simd::Octaword model;                       /* 0x20: 60 units long, stretched to the length of the beam */
    simd::Octaword f40;
    simd::Octaword firstObject, secondObject;   /* 0x60: objects at the ends, or empty */
    simd::Octaword firstPoint, secondPoint;     /* 0xA0: transforms at the ends where there is no object */
    simd::Octaword effect;                      /* 0xE0: "damage2player" hurts who touches it */
};

/* A beam between two points that reports or hurts the player who touches it. 0x1B0 bytes. */
struct InfraredRaysEntity : Entity {
    u8 pad58[0x60 - 0x58];
    InfraredRaysEntitySettings settings;        /* 0x60 */
    bool started;                               /* 0x160 */
    Entity *first, *second;                     /* 0x164: settings.firstObject and secondObject, or 0 */
    void **models, **modelsEnd, **modelsLimit;  /* 0x16C */
    void **parts, **partsEnd, **partsLimit;     /* 0x178 */
    void *model;                                /* 0x184: the beam */
    f32 time;                                   /* 0x188 */
    f32 touchTime;                              /* 0x18C: since the last touch */
    InfraredRaysEntityTrigger trigger;          /* 0x190: on while something touches the beam */
    s32 messages[2];                            /* 0x1A8: query("MessagePipe") */

    InfraredRaysEntity();
    virtual ~InfraredRaysEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void update();
};

#endif
