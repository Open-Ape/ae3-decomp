#ifndef GAME_ENTITY_RCCARENTITY_H
#define GAME_ENTITY_RCCARENTITY_H

#include "game/entity.h"

struct RCCarVectorTrack {
    f32 time, duration;
    s32 curve, padC;
    simd::Vector value, start, end;
};

struct RCCarTrack {
    f32 time, duration;
    s32 curve;
    f32 value, start, end;
};

/* The model as func_0033A08C makes it. */
struct RCCarModel {
    void *model;
    u8 pad04[0x24];
    f32 width, height;              /* 0x28 */
    u8 pad30[0x10];
};

/* The remote control car of the player. */
struct RCCarEntity : Entity {
    void *owner;                    /* 0x58 */
    u8 pad5C[4];
    const void *partMethods;        /* 0x60: the part that query gives out as "rccar" */
    u8 pad64[0x80 - 0x64];
    RCCarEntity *partOwner;         /* 0x80 */
    u8 pad84[0x90 - 0x84];
    RCCarModel model;               /* 0x90 */
    RCCarVectorTrack path;          /* 0xD0: where it is, without the height */
    RCCarTrack height;              /* 0x110 */
    u8 pad128[0x1A0 - 0x128];
    simd::Vector forward;           /* 0x1A0 */
    u8 pad1B0[0x220 - 0x1B0];
    f32 tiltTime, tiltDuration;     /* 0x220 */
    f32 (*tiltCurve)(f32);
    s32 pad22C;
    f32 tilt, tiltStart, tiltEnd;   /* 0x230 */
    u8 pad23C[0x2C0 - 0x23C];
    RCCarVectorTrack velocity;      /* 0x2C0 */
    RCCarTrack velocityY;           /* 0x300 */
    u8 pad318[8];
    simd::Vector up;                /* 0x320 */
    u8 pad330[0x10];
    simd::Vector transform[4];      /* 0x340: matrix of the model */
    u8 pad380[0x3B0 - 0x380];
    simd::Vector normal;            /* 0x3B0: of the ground */
    simd::Vector center;            /* 0x3C0 */
    f32 radius;                     /* 0x3D0 */
    u8 pad3D4[0xC];
    s64 serial;                     /* 0x3E0: of its hits */
    s32 f3E8;
    f32 time;                       /* 0x3EC: since it was made */
    s32 f3F0;
    s32 hitWait;                    /* 0x3F4: frames until the next hit */
    bool ramming;                   /* 0x3F8: hits what it touches */
    bool visible;                   /* 0x3F9 */
    bool f3FA;
    bool airborne, stopped;         /* 0x3FB */
    s32 f400;
    u16 trail[2];                   /* 0x404: handle of the effect behind it */
    u8 pad408[8];
    simd::Vector trailPosition, trailDirection; /* 0x410 */
    s32 f430;
    const void *forceMethods;       /* 0x434: the part that query gives out as "force" */
    RCCarEntity *forceOwner;        /* 0x438 */

    RCCarEntity(void *owner, const simd::Octaword &name, u128 position, u128 direction);
    virtual ~RCCarEntity() throw();
    virtual void *query(u128 part);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};                                  /* 0x440 */

#endif
