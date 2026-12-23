#ifndef GAME_ENTITY_BULLETENTITY_006AEAB8_H
#define GAME_ENTITY_BULLETENTITY_006AEAB8_H

#include "game/entity.h"

/* One record of the table "w_bullet.exdb": both bullet classes read it. */
struct BulletParams {
    u8 pad00[0x20];
    simd::Octaword motion;      /* 0x20: motion of the model, or empty */
    u128 hitKind;               /* 0x40 */
    u8 pad50[0x10];
    simd::Octaword hitEffect;   /* 0x60 */
    simd::Octaword startEffect; /* 0x80 */
    simd::Octaword wallEffect;  /* 0xA0 */
    simd::Octaword endEffect;   /* 0xC0: when its time is over */
    simd::Octaword trailEffect; /* 0xE0 */
    simd::Octaword model;       /* 0x100: or empty */
    simd::Octaword hitSound;    /* 0x120 */
    simd::Octaword startSound;  /* 0x140 */
    simd::Octaword wallSound;   /* 0x160 */
    u8 pad180[0x20];
    f32 wallRadius;             /* 0x1A0 */
    f32 power;                  /* 0x1A4 */
    f32 lifetime;               /* 0x1A8 */
    f32 scale;                  /* 0x1AC */
    f32 hitRadius;              /* 0x1B0 */
    f32 range;                  /* 0x1B4: for func_00285EEC */
    f32 speed;                  /* 0x1B8 */
    f32 angleSpeed;             /* 0x1BC */
    s32 goesOn;                 /* 0x1C0: a hit does not end it */
    u8 pad1C4[0xC];
};  /* 0x1D0 */

/* What query("weapon") gives to others: which shot this is and what happened to it last (func_00239494 writes the event). */
struct BulletEntity_006AEAB8Link {
    s32 shot;               /* 0 */
    BulletParams *params;
    u32 event;              /* 1: its time is over, 2: it hit an object, 3: it hit a wall, 4: it was hit */
    Entity *target;         /* what it hit */
    void *listener;         /* gets the events, or 0 (func_0023944C) */
};

/* A bullet that flies straight on until it hits an object or a wall or its time is over. */
struct BulletEntity_006AEAB8 : Entity {
    u8 pad58[8];
    simd::Vector location, previous;    /* 0x60, 0x70: now and in the last frame */
    simd::Vector direction;             /* 0x80 */
    simd::Vector velocity;              /* 0x90 */
    simd::Vector orientation;           /* 0xA0: quaternion */
    f32 motionTime;                     /* 0xB0 */
    f32 timeLeft;                       /* 0xB4 */
    f32 angle;                          /* 0xB8: around its direction */
    BulletParams *params;               /* 0xBC */
    BulletParams *ownParams;            /* 0xC0: a copy that others may change, made by the first query */
    BulletEntity_006AEAB8Link link;     /* 0xC4 */
    bool hitWall;                       /* 0xD8 */
    u8 padD9[7];
    simd::Vector wallNormal;            /* 0xE0 */
    s32 hitTest;                        /* 0xF0: 0 sphere, 1 line, 2 capsule from the last place to this one */
    Entity *source;                     /* 0xF4: who fired it; it does not hit him */
    s64 serial;                         /* 0xF8 */
    bool active;                        /* 0x100: it can hit */
    bool f101;
    u8 pad102[2];
    void *model;                        /* 0x104 */
    u16 trail[2];                       /* 0x108: handle of the trail effect */
    u8 pad10C[4];

    BulletEntity_006AEAB8();
    virtual ~BulletEntity_006AEAB8() throw();
    virtual void *query(u128 part);
    virtual void onKill();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};  /* 0x110 */

#endif
