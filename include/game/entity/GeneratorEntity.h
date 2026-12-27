#ifndef GAME_ENTITY_GENERATORENTITY_H
#define GAME_ENTITY_GENERATORENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* What the object is made from. 0x170 bytes. */
typedef struct GeneratorEntitySettings {
    SimdOctaword name;
    SimdOctaword trigger;             /* 0x020: the object whose "Trigger" starts it */
    SimdOctaword kind;                /* 0x040: "Monkey", "Enemy" or "se" */
    u8 pad060;
    b8 atOnce;                        /* 0x061: does not wait for the trigger */
    u8 pad062[0x70 - 0x62];
    SimdOctaword sound;               /* 0x070: for the kind "se" */
    b8 f090;                          /* preDraw works only with it */
    SimdOctaword monkey;              /* 0x0A0: name of the monkey to create */
    SimdOctaword place;               /* 0x0C0: name of the transform where it comes */
    s32 f0E0;
    SimdOctaword f0F0, f110, f130;    /* for the monkey, or empty */
    u8 pad150[0x170 - 0x150];
} GeneratorEntitySettings;

/* Creates a monkey or starts a sound, once, and is gone. 0x200 bytes. */
#ifdef __cplusplus
struct GeneratorEntity : Entity {
#else
typedef struct GeneratorEntity {
    ENTITY_FIELDS
#endif
    f32 time;                           /* 0x58 */
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x5C */
#else
    u8 trigger[0x18];
#endif
    b8 used;                            /* 0x74 */
    u8 pad75[0x80 - 0x75];
    GeneratorEntitySettings settings;   /* 0x80 */
    b8 done;                            /* 0x1F0: the monkey is created */
    u8 pad1F1[0x200 - 0x1F1];
#ifdef __cplusplus

    GeneratorEntity();
    virtual ~GeneratorEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void update();
};
#else
} GeneratorEntity;
#endif

#endif
