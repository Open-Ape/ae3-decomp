#ifndef GAME_ENTITY_GENERATORENTITY_H
#define GAME_ENTITY_GENERATORENTITY_H

#include "game/entity.h"

/* What query("Trigger") returns: a switch with its own table. */
struct GeneratorEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 value;              /* 0 at first; FogHandlerEntity_update blends by it */
    bool next;              /* preDraw copies it to on */
};

/* What the object is made from. 0x170 bytes. */
struct GeneratorEntitySettings {
    simd::Octaword name;
    simd::Octaword trigger;             /* 0x020: the object whose "Trigger" starts it */
    simd::Octaword kind;                /* 0x040: "Monkey", "Enemy" or "se" */
    u8 pad060;
    bool atOnce;                        /* 0x061: does not wait for the trigger */
    u8 pad062[0x70 - 0x62];
    simd::Octaword sound;               /* 0x070: for the kind "se" */
    bool f090;                          /* preDraw works only with it */
    simd::Octaword monkey;              /* 0x0A0: name of the monkey to create */
    simd::Octaword place;               /* 0x0C0: name of the transform where it comes */
    s32 f0E0;
    simd::Octaword f0F0, f110, f130;    /* for the monkey, or empty */
    u8 pad150[0x170 - 0x150];
};

/* Creates a monkey or starts a sound, once, and is gone. 0x200 bytes. */
struct GeneratorEntity : Entity {
    f32 time;                           /* 0x58 */
    GeneratorEntityTrigger trigger;     /* 0x5C */
    bool used;                          /* 0x74 */
    GeneratorEntitySettings settings;   /* 0x80 */
    bool done;                          /* 0x1F0: the monkey is created */

    GeneratorEntity();
    virtual ~GeneratorEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void update();
};

#endif
