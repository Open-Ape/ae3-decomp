#ifndef GAME_ENTITY_BULLETENTITY_006A4030_H
#define GAME_ENTITY_BULLETENTITY_006A4030_H

#include "game/entity/BulletEntity_006AEAB8.h"

/* The same as BulletEntity_006AEAB8Link, but no function gives it to others. */
struct BulletEntity_006A4030Link {
    s32 shot;               /* 0 */
    BulletParams *params;
    u32 event;              /* 1: its time is over, 2: it hit an object, 3: it hit a wall, 4: it was hit */
    Entity *target;         /* what it hit */
    void *listener;         /* gets the events, or 0 (func_0023944C) */
};

/* A bullet that turns to the player while it is far from him. Its vectors are in the space of the matrix D_0072DD10. */
struct BulletEntity_006A4030 : Entity {
    u8 pad58[8];
    simd::Vector location, previous;    /* 0x60, 0x70: now and in the last frame */
    simd::Vector direction;             /* 0x80 */
    simd::Vector velocity;              /* 0x90 */
    simd::Vector orientation;           /* 0xA0: quaternion */
    f32 timeLeft;                       /* 0xB0 */
    f32 angle;                          /* 0xB4: around its direction */
    BulletParams *params;               /* 0xB8 */
    BulletParams *ownParams;            /* 0xBC */
    BulletEntity_006A4030Link link;     /* 0xC0 */
    bool hitWall;                       /* 0xD4 */
    u8 padD5[0xB];
    simd::Vector wallNormal;            /* 0xE0 */
    s32 hitTest;                        /* 0xF0: always 0 */
    Entity *source;                     /* 0xF4: who fired it; it does not hit him */
    s64 serial;                         /* 0xF8 */
    bool active;                        /* 0x100: it can hit */
    u8 pad101[0xF];
    simd::Vector aimOffset;             /* 0x110: random; it flies to this place beside the player */
    void *model;                        /* 0x120 */
    u16 trail[2];                       /* 0x124: handle of the trail effect */
    u8 pad128[8];

    BulletEntity_006A4030();
    virtual ~BulletEntity_006A4030() throw();
    virtual void onKill();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};  /* 0x130 */

#endif
