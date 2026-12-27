#ifndef GAME_ENTITY_STONEENTITY_THROWN_H
#define GAME_ENTITY_STONEENTITY_THROWN_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* One record of the table "w_stone.exdb". */
typedef struct StoneEntity_ThrownParams {
    u8 pad00[0x20];
    SimdOctaword type;        /* 0x20: words for the flags of the flight (LetterFlags_parse) */
    u8 pad40[0x20];
    u128 hitKind;               /* 0x60 */
    u8 pad70[0x10];
    SimdOctaword bounceEffect;    /* 0x80 */
    SimdOctaword struckEffect;    /* 0xA0: something hits it */
    SimdOctaword hitEffect;   /* 0xC0 */
    SimdOctaword startEffect; /* 0xE0 */
    SimdOctaword trailEffect; /* 0x100 */
    char model[0x20];           /* 0x120 */
    SimdOctaword bounceSound; /* 0x140 */
    u8 pad160[0x20];
    SimdOctaword hitSound;    /* 0x180 */
    SimdOctaword startSound;  /* 0x1A0 */
    f32 wallRadius;             /* 0x1C0 */
    f32 power;                  /* 0x1C4 */
    f32 gravity;                /* 0x1C8 */
    f32 lifetime;               /* 0x1CC */
    f32 bounce;                 /* 0x1D0: the part of the speed that stays, 0: it breaks at once */
    f32 scale;                  /* 0x1D4 */
    f32 radius;                 /* 0x1D8 */
    f32 range;                  /* 0x1DC: for shadow_addBelow */
    f32 speed;                  /* 0x1E0 */
    u8 pad1E4[0xC];
} StoneEntity_ThrownParams;  /* 0x1F0 */

/* A thrown stone: falls, bounces off walls and off objects that reflect it. */
#ifdef __cplusplus
struct StoneEntity_Thrown : Entity {
#else
typedef struct StoneEntity_Thrown {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SimdVector location, previous;      /* 0x60, 0x70: now and in the last frame */
    SimdVector direction;               /* 0x80 */
    SimdVector acceleration;            /* 0x90 */
    SimdVector velocity;                /* 0xA0 */
    SimdVector rotation[4];             /* 0xB0: matrix */
    SimdVector turn[4];                 /* 0xF0: matrix; the rotation of one frame */
    f32 timeLeft;                       /* 0x130 */
    b8 alongVelocity;                   /* 0x134: the model points where it flies and does not turn */
    b8 active;                          /* 0x135: it can hit */
    b8 effectDone;                      /* 0x136: the bounce effect plays only once */
    u8 pad137;
    s32 bounces;                        /* 0x138 */
    StoneEntity_ThrownParams *params;     /* 0x13C */
    StoneEntity_ThrownParams *ownParams;  /* 0x140: a copy that others may change, made by the first query */
#ifdef __cplusplus
    WeaponPart link;                    /* 0x144 */
#else
    u8 link[0x14];
#endif
    Entity *source;                     /* 0x158: handle (EntityHandle_construct); who threw it */
    s32 sourceStamp;
    s64 serial;                         /* 0x160 */
    b8 hitWall;                         /* 0x168 */
    u8 pad169[0x170 - 0x169];
    SimdVector wallNormal;              /* 0x170 */
    void *model;                        /* 0x180 */
    u16 trail[2];                       /* 0x184: handle of the trail effect */
#ifdef __cplusplus

    StoneEntity_Thrown();
    virtual ~StoneEntity_Thrown() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onKill();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} StoneEntity_Thrown;
#endif
 /* 0x190 */

#endif
