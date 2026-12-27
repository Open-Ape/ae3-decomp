#ifndef GAME_ENTITY_HEROSWITCHENTITY_H
#define GAME_ENTITY_HEROSWITCHENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* The virtual table is in the data of the game. */
#pragma interface

/* What the object is made from. 0x60 bytes. */
typedef struct HeroSwitchEntitySettings {
    SimdOctaword name;
    SimdOctaword place;   /* 0x20: name of its transform */
    SimdOctaword target;  /* 0x40: the object whose "ValueIfc" gets trigger.value */
} HeroSwitchEntitySettings;

/* A wheel that the player turns by blows; fast enough, it switches its target on for a while. 0x130 bytes. */
#ifdef __cplusplus
struct HeroSwitchEntity : Entity {
#else
typedef struct HeroSwitchEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    HeroSwitchEntitySettings settings;          /* 0x60 */
    void *base, *wheel, *panel;                 /* 0xC0: the three models */
    void **models, **modelsEnd, **modelsLimit;  /* 0xCC */
    void **values, **valuesEnd, **valuesLimit;  /* 0xD8: has spin */
    s32 step;                                   /* 0xE4: 0 still, 1 turning, 2 switched on */
    f32 touchTime;                              /* 0xE8: since the player touched it */
    s32 messages[2];                            /* 0xEC: query("MessagePipe") */
#ifdef __cplusplus
    TriggerPart trigger;                        /* 0xF4: its value goes from 1 to 0 in the 15 seconds after the wheel switched */
#else
    u8 trigger[0x18];
#endif
    f32 speed;                                  /* 0x10C: of the wheel: 3 more for each blow, 1 less per second; switches at 8 */
    f32 angle;                                  /* 0x110: of the panel */
    void *spin;                                 /* 0x114: value that is added to angle in each frame */
    f32 onTime;                                 /* 0x118: seconds since it was switched on */
    s32 onFrames;                               /* 0x11C */
    Entity *target;                             /* 0x120: from settings.target */
    f32 hitTime;                                /* 0x124: since the last blow */
    b8 hit;                                     /* 0x128 */
    u8 pad129[0x130 - 0x129];
#ifdef __cplusplus

    HeroSwitchEntity();
    virtual ~HeroSwitchEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void update();
};
#else
} HeroSwitchEntity;
#endif

#endif
