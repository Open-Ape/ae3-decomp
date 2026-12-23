#ifndef GAME_ENTITY_STONEENTITY_006AEA10_H
#define GAME_ENTITY_STONEENTITY_006AEA10_H

#include "game/entity.h"

/* One record of the table "w_stone.exdb". */
struct StoneEntity_006AEA10Params {
    u8 pad00[0x20];
    simd::Octaword type;        /* 0x20: words for the flags of the flight (func_00370810) */
    u8 pad40[0x20];
    u128 hitKind;               /* 0x60 */
    u8 pad70[0x10];
    simd::Octaword bounceEffect;    /* 0x80 */
    simd::Octaword struckEffect;    /* 0xA0: something hits it */
    simd::Octaword hitEffect;   /* 0xC0 */
    simd::Octaword startEffect; /* 0xE0 */
    simd::Octaword trailEffect; /* 0x100 */
    char model[0x20];           /* 0x120 */
    simd::Octaword bounceSound; /* 0x140 */
    u8 pad160[0x20];
    simd::Octaword hitSound;    /* 0x180 */
    simd::Octaword startSound;  /* 0x1A0 */
    f32 wallRadius;             /* 0x1C0 */
    f32 power;                  /* 0x1C4 */
    f32 gravity;                /* 0x1C8 */
    f32 lifetime;               /* 0x1CC */
    f32 bounce;                 /* 0x1D0: the part of the speed that stays, 0: it breaks at once */
    f32 scale;                  /* 0x1D4 */
    f32 radius;                 /* 0x1D8 */
    f32 range;                  /* 0x1DC: for func_00285EEC */
    f32 speed;                  /* 0x1E0 */
    u8 pad1E4[0xC];
};  /* 0x1F0 */

/* What query("weapon") gives to others: which shot this is and what happened to it last (func_00239494 writes the event). */
struct StoneEntity_006AEA10Link {
    s32 shot;               /* 1 */
    StoneEntity_006AEA10Params *params;
    u32 event;              /* 1: its time is over, 2: it hit an object, 3: it hit a wall, 4: it was hit */
    Entity *target;         /* what it hit */
    void *listener;         /* gets the events, or 0 (func_0023944C) */
};

/* A thrown stone: falls, bounces off walls and off objects that reflect it. */
struct StoneEntity_006AEA10 : Entity {
    u8 pad58[8];
    simd::Vector location, previous;    /* 0x60, 0x70: now and in the last frame */
    simd::Vector direction;             /* 0x80 */
    simd::Vector acceleration;          /* 0x90 */
    simd::Vector velocity;              /* 0xA0 */
    simd::Vector rotation[4];           /* 0xB0: matrix */
    simd::Vector turn[4];               /* 0xF0: matrix; the rotation of one frame */
    f32 timeLeft;                       /* 0x130 */
    bool alongVelocity;                 /* 0x134: the model points where it flies and does not turn */
    bool active;                        /* 0x135: it can hit */
    bool effectDone;                    /* 0x136: the bounce effect plays only once */
    u8 pad137;
    s32 bounces;                        /* 0x138 */
    StoneEntity_006AEA10Params *params;     /* 0x13C */
    StoneEntity_006AEA10Params *ownParams;  /* 0x140: a copy that others may change, made by the first query */
    StoneEntity_006AEA10Link link;      /* 0x144 */
    Entity *source;                     /* 0x158: handle (EntityHandle_construct); who threw it */
    s32 sourceStamp;
    s64 serial;                         /* 0x160 */
    bool hitWall;                       /* 0x168 */
    u8 pad169[7];
    simd::Vector wallNormal;            /* 0x170 */
    void *model;                        /* 0x180 */
    u16 trail[2];                       /* 0x184: handle of the trail effect */
    u8 pad188[8];

    StoneEntity_006AEA10();
    virtual ~StoneEntity_006AEA10() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onKill();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};  /* 0x190 */

#endif
