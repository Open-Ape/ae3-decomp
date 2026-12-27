#ifndef GAME_ENTITY_RCCARENTITY_H
#define GAME_ENTITY_RCCARENTITY_H

#include "game/entity.h"

typedef struct RCCarVectorTrack {
    f32 time, duration;
    s32 curve, padC;
    SimdVector value, start, end;
} RCCarVectorTrack;

typedef struct RCCarTrack {
    f32 time, duration;
    s32 curve;
    f32 value, start, end;
} RCCarTrack;

/* The model as ModelNode_construct makes it. */
typedef struct RCCarModel {
    void *model;
    u8 pad04[0x24];
    f32 width, height;              /* 0x28 */
    u8 pad30[0x10];
} RCCarModel;

/* The remote control car of the player. */
#ifdef __cplusplus
struct RCCarEntity : Entity {
#else
typedef struct RCCarEntity {
    ENTITY_FIELDS
#endif
    void *owner;                    /* 0x58 */
    u8 pad5C[0x60 - 0x5C];
    const void *partMethods;        /* 0x60: the part that query gives out as "rccar" */
    u8 pad64[0x80 - 0x64];
    struct RCCarEntity *partOwner;         /* 0x80 */
    u8 pad84[0x90 - 0x84];
    RCCarModel model;               /* 0x90 */
    RCCarVectorTrack path;          /* 0xD0: where it is, without the height */
    RCCarTrack height;              /* 0x110 */
    u8 pad128[0x1A0 - 0x128];
    SimdVector forward;             /* 0x1A0 */
    u8 pad1B0[0x220 - 0x1B0];
    f32 tiltTime, tiltDuration;     /* 0x220 */
    f32 (*tiltCurve)(f32);
    s32 pad22C;
    f32 tilt, tiltStart, tiltEnd;   /* 0x230 */
    u8 pad23C[0x2C0 - 0x23C];
    RCCarVectorTrack velocity;      /* 0x2C0 */
    RCCarTrack velocityY;           /* 0x300 */
    u8 pad318[0x320 - 0x318];
    SimdVector up;                  /* 0x320 */
    u8 pad330[0x340 - 0x330];
    SimdVector transform[4];        /* 0x340: matrix of the model */
    u8 pad380[0x3B0 - 0x380];
    SimdVector normal;              /* 0x3B0: of the ground */
    SimdVector center;              /* 0x3C0 */
    f32 radius;                     /* 0x3D0 */
    u8 pad3D4[0x3E0 - 0x3D4];
    s64 serial;                     /* 0x3E0: of its hits */
    s32 f3E8;
    f32 time;                       /* 0x3EC: since it was made */
    s32 f3F0;
    s32 hitWait;                    /* 0x3F4: frames until the next hit */
    b8 ramming;                     /* 0x3F8: hits what it touches */
    b8 visible;                     /* 0x3F9 */
    b8 f3FA;
    b8 airborne, stopped;           /* 0x3FB */
    u8 pad3FD[0x400 - 0x3FD];
    s32 f400;
    u16 trail[2];                   /* 0x404: handle of the effect behind it */
    u8 pad408[0x410 - 0x408];
    SimdVector trailPosition, trailDirection;   /* 0x410 */
    s32 f430;
    const void *forceMethods;       /* 0x434: the part that query gives out as "force" */
    struct RCCarEntity *forceOwner;        /* 0x438 */
    u8 pad43C[0x440 - 0x43C];
#ifdef __cplusplus

    RCCarEntity(void *owner, const simd::Octaword &name, u128 position, u128 direction);
    virtual ~RCCarEntity() throw();
    virtual void *query(u128 part);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} RCCarEntity;
#endif
                                 /* 0x440 */

#endif
