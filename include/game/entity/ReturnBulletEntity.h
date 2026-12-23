#ifndef GAME_ENTITY_RETURNBULLETENTITY_H
#define GAME_ENTITY_RETURNBULLETENTITY_H

#include "game/entity.h"

/* One record of the table "w_returnbullet.exdb". */
struct ReturnBulletEntityParams {
    u8 pad00[0x40];
    u128 hitKind;               /* 0x40 */
    u8 pad50[0x10];
    simd::Octaword hitEffect;   /* 0x60 */
    simd::Octaword startEffect; /* 0x80 */
    simd::Octaword wallEffect;  /* 0xA0 */
    simd::Octaword endEffect;   /* 0xC0: when its time is over */
    simd::Octaword trailEffect; /* 0xE0 */
    simd::Octaword bodyEffect;  /* 0x100 */
    simd::Octaword tipEffect;   /* 0x120 */
    simd::Octaword turnEffect;  /* 0x140: a hit turns it */
    simd::Octaword model;       /* 0x160: or empty */
    simd::Octaword hitSound;    /* 0x180 */
    simd::Octaword startSound;  /* 0x1A0 */
    simd::Octaword wallSound;   /* 0x1C0 */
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
    f32 range;                  /* 0x224: for func_00285EEC */
    f32 followMinCosine;        /* 0x228: it no longer follows when the target is further to the side */
    u8 pad22C[4];
    f32 turnAngle;              /* 0x230: per frame */
    u8 pad234[4];
    f32 speed;                  /* 0x238 */
    u8 pad23C[4];
};  /* 0x240 */

/* The last eight hits, so that one blow counts once. */
struct ReturnBulletEntityHits {
    Hit hits[8];
    s32 next;
};

/* What query("weapon") gives to others: which shot this is and what happened to it last (func_00239494 writes the event). */
struct ReturnBulletEntityLink {
    s32 shot;               /* 6 */
    ReturnBulletEntityParams *params;
    u32 event;              /* 1: its time is over, 2: it hit an object, 3: it hit a wall, 4: it was hit */
    Entity *target;         /* what it hit */
    void *listener;         /* gets the events, or 0 (func_0023944C) */
};

/* A shot that follows its target. A hit turns it: it then flies to the nearest object in front of it. */
struct ReturnBulletEntity : Entity {
    bool returned;                      /* 0x58: a hit turned it */
    u8 pad59[7];
    simd::Vector returnDirection;       /* 0x60 */
    simd::Vector location, previous;    /* 0x70, 0x80: now and in the last frame */
    simd::Vector direction;             /* 0x90 */
    f32 speed, acceleration;            /* 0xA0, 0xA4 */
    f32 time;                           /* 0xA8 */
    bool following;                     /* 0xAC */
    bool active;                        /* 0xAD: it can hit */
    u8 padAE[2];
    Entity *source;                     /* 0xB0: handle (EntityHandle_construct); it does not hit him */
    s32 sourceStamp;
    Entity *target;                     /* 0xB8: handle */
    s32 targetStamp;
    ReturnBulletEntityHits hits;        /* 0xC0 */
    ReturnBulletEntityParams *params;       /* 0x350 */
    ReturnBulletEntityParams *ownParams;    /* 0x354: a copy that others may change, made by the first query */
    ReturnBulletEntityLink link;        /* 0x358 */
    u8 pad36C[4];
    s64 serial;                         /* 0x370 */
    void *model;                        /* 0x378 */
    u16 body[2];                        /* 0x37C: handle of the effect around it */
    u16 trail[2];                       /* 0x380: handle of the trail effect */
    u8 pad384[0xC];

    ReturnBulletEntity();
    virtual ~ReturnBulletEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onKill();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};  /* 0x390 */

#endif
