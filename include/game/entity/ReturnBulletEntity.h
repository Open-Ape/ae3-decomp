#ifndef GAME_ENTITY_RETURNBULLETENTITY_H
#define GAME_ENTITY_RETURNBULLETENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* One record of the table "w_returnbullet.exdb". */
typedef struct ReturnBulletEntityParams {
    u8 pad00[0x40];
    u128 hitKind;               /* 0x40 */
    u8 pad50[0x10];
    SimdOctaword hitEffect;   /* 0x60 */
    SimdOctaword startEffect; /* 0x80 */
    SimdOctaword wallEffect;  /* 0xA0 */
    SimdOctaword endEffect;   /* 0xC0: when its time is over */
    SimdOctaword trailEffect; /* 0xE0 */
    SimdOctaword bodyEffect;  /* 0x100 */
    SimdOctaword tipEffect;   /* 0x120 */
    SimdOctaword turnEffect;  /* 0x140: a hit turns it */
    SimdOctaword model;       /* 0x160: or empty */
    SimdOctaword hitSound;    /* 0x180 */
    SimdOctaword startSound;  /* 0x1A0 */
    SimdOctaword wallSound;   /* 0x1C0 */
    u8 pad1E0[0x20];
    f32 acceleration;           /* 0x200 */
    f32 turnSpeedUp;            /* 0x204: times this when a hit turns it */
    f32 turnMinCosine;          /* 0x208: how far in front the new target must be */
    f32 turnRadius;             /* 0x20C: how near the new target must be */
    f32 radius;                 /* 0x210 */
    f32 power;                  /* 0x214 */
    f32 lifetime;               /* 0x218 */
    f32 scale;                  /* 0x21C */
    f32 shapeRadius;            /* 0x220: others can hit it here, 0: nobody can */
    f32 range;                  /* 0x224: for shadow_addBelow */
    f32 followMinCosine;        /* 0x228: it no longer follows when the target is further to the side */
    u8 pad22C[4];
    f32 turnAngle;              /* 0x230: per frame */
    u8 pad234[4];
    f32 speed;                  /* 0x238 */
    u8 pad23C[4];
} ReturnBulletEntityParams;  /* 0x240 */

#ifdef __cplusplus
/* The last eight hits, so that one blow counts once. */
struct ReturnBulletEntityHits {
    Hit hits[8];
    s32 next;
};
#endif

/* A shot that follows its target. A hit turns it: it then flies to the nearest object in front of it. */
#ifdef __cplusplus
struct ReturnBulletEntity : Entity {
#else
typedef struct ReturnBulletEntity {
    ENTITY_FIELDS
#endif
    b8 returned;                        /* 0x58: a hit turned it */
    u8 pad59[0x60 - 0x59];
    SimdVector returnDirection;         /* 0x60 */
    SimdVector location, previous;      /* 0x70, 0x80: now and in the last frame */
    SimdVector direction;               /* 0x90 */
    f32 speed, acceleration;            /* 0xA0, 0xA4 */
    f32 time;                           /* 0xA8 */
    b8 following;                       /* 0xAC */
    b8 active;                          /* 0xAD: it can hit */
    u8 padAE[0xB0 - 0xAE];
    Entity *source;                     /* 0xB0: handle (EntityHandle_construct); it does not hit him */
    s32 sourceStamp;
    Entity *target;                     /* 0xB8: handle */
    s32 targetStamp;
#ifdef __cplusplus
    ReturnBulletEntityHits hits;        /* 0xC0 */
#else
    u8 hits[0x290];
#endif
    ReturnBulletEntityParams *params;       /* 0x350 */
    ReturnBulletEntityParams *ownParams;    /* 0x354: a copy that others may change, made by the first query */
#ifdef __cplusplus
    WeaponPart link;                    /* 0x358 */
#else
    u8 link[0x14];
#endif
    u8 pad36C[0x370 - 0x36C];
    s64 serial;                         /* 0x370 */
    void *model;                        /* 0x378 */
    u16 body[2];                        /* 0x37C: handle of the effect around it */
    u16 trail[2];                       /* 0x380: handle of the trail effect */
    u8 pad384[0x390 - 0x384];
#ifdef __cplusplus

    ReturnBulletEntity();
    virtual ~ReturnBulletEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onKill();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} ReturnBulletEntity;
#endif
 /* 0x390 */

#endif
