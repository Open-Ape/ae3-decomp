#ifndef GAME_ENTITY_HEROSWITCHENTITY_H
#define GAME_ENTITY_HEROSWITCHENTITY_H

#include "game/entity.h"

/* The virtual table is in the data of the game. */
#pragma interface

/* What query("Trigger") returns: a switch with its own table. */
struct HeroSwitchEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 value;              /* 0 at first; FogHandlerEntity_update blends by it */
    bool next;              /* preDraw copies it to on */
};

/* What the object is made from. 0x60 bytes. */
struct HeroSwitchEntitySettings {
    simd::Octaword name;
    simd::Octaword place;   /* 0x20: name of its transform */
    simd::Octaword target;  /* 0x40: the object whose "ValueIfc" gets trigger.value */
};

/* A wheel that the player turns by blows; fast enough, it switches its target on for a while. 0x130 bytes. */
struct HeroSwitchEntity : Entity {
    u8 pad58[0x60 - 0x58];
    HeroSwitchEntitySettings settings;          /* 0x60 */
    void *base, *wheel, *panel;                 /* 0xC0: the three models */
    void **models, **modelsEnd, **modelsLimit;  /* 0xCC */
    void **values, **valuesEnd, **valuesLimit;  /* 0xD8: has spin */
    s32 step;                                   /* 0xE4: 0 still, 1 turning, 2 switched on */
    f32 touchTime;                              /* 0xE8: since the player touched it */
    s32 messages[2];                            /* 0xEC: query("MessagePipe") */
    HeroSwitchEntityTrigger trigger;            /* 0xF4: its value goes from 1 to 0 in the 15 seconds after the wheel switched */
    f32 speed;                                  /* 0x10C: of the wheel: 3 more for each blow, 1 less per second; switches at 8 */
    f32 angle;                                  /* 0x110: of the panel */
    void *spin;                                 /* 0x114: value that is added to angle in each frame */
    f32 onTime;                                 /* 0x118: seconds since it was switched on */
    s32 onFrames;                               /* 0x11C */
    Entity *target;                             /* 0x120: from settings.target */
    f32 hitTime;                                /* 0x124: since the last blow */
    bool hit;                                   /* 0x128 */

    HeroSwitchEntity();
    virtual ~HeroSwitchEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void update();
};

#endif
