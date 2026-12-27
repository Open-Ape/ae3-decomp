#ifndef GAME_ENTITY_MGSBOMBENTITY_H
#define GAME_ENTITY_MGSBOMBENTITY_H

#include "game/entity.h"

/* A record of the weapon tables; the bomb, the grenade and the mine read the same places. */
typedef struct MGSBombRecord {
    u8 pad0[0x40];
    u128 damageKind;            /* 0x40 */
    u8 pad50[0x30];
    SimdOctaword explosionEffect; /* 0x80 */
    u8 padA0[0x60];
    char modelName[0x20];       /* 0x100 */
    SimdOctaword bounceSound; /* 0x120 */
    u8 pad140[0x20];
    SimdOctaword explosionSound; /* 0x160 */
    u8 pad180[0x20];
    f32 hitRadius;              /* 0x1A0: of the flying grenade */
    f32 power;                  /* 0x1A4 */
    f32 explosionRadius;        /* 0x1A8 */
    f32 duration;               /* 0x1AC */
    u8 pad1B0[0xC];
    f32 damping;                /* 0x1BC: lost when it bounces */
    f32 scale;                  /* 0x1C0 */
    f32 shapeRadius;            /* 0x1C4 */
    f32 shadowRadius;           /* 0x1C8 */
} MGSBombRecord;

/* A bomb that lies on the ground and explodes after a time, when it is hit, or when nothing is below it. Size 0x90. */
#ifdef __cplusplus
struct MGSBombEntity : Entity {
#else
typedef struct MGSBombEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SimdVector place;           /* 0x60 */
    s64 serial;                 /* 0x70 */
    MGSBombRecord *record;      /* 0x78 */
    void *model;                /* 0x7C */
    f32 timer;                  /* 0x80: it explodes when this is below 0 */
    s32 flags;                  /* 0x84: 1 = the timer runs */
    Entity *owner;              /* 0x88 */
    struct MGSBombEntity *next;        /* 0x8C: the list of all bombs */
#ifdef __cplusplus

    MGSBombEntity();
    virtual ~MGSBombEntity() throw();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} MGSBombEntity;
#endif

#endif
