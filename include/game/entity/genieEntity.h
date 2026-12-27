#ifndef GAME_ENTITY_GENIEENTITY_H
#define GAME_ENTITY_GENIEENTITY_H

#include "game/entity.h"

/* A vector on its way from one value to another. */
typedef struct GenieVectorTrack {
    f32 time, duration;
    f32 (*curve)(f32);
    s32 padC;
    SimdVector value, start, end;
} GenieVectorTrack;

/* The same for a number. */
typedef struct GenieTrack {
    f32 time, duration;
    f32 (*curve)(f32);
    f32 value, start, end;
} GenieTrack;

typedef struct GenieAngleTrack {
    f32 time, duration;
    f32 (*curve)(f32);
    f32 fC;
    f32 value, start, end;
} GenieAngleTrack;

#ifdef __cplusplus
/* The last eight hits, so that one blow counts once. */
struct GenieHits {
    Hit entry[8];
    s32 next;
};
#endif

/* The genie that follows the player. */
#ifdef __cplusplus
struct genieEntity : Entity {
#else
typedef struct genieEntity {
    ENTITY_FIELDS
#endif
    void **partMethods;             /* 0x58: table of the part that query gives away */
    f32 clock;
    struct genieEntity *self;              /* 0x60 */
    void *owner;                    /* 0x64 */
    void *model;                    /* 0x68 */
    u8 pad6C[0x70 - 0x6C];
    GenieVectorTrack path;          /* 0x70: where it is, without the height */
    GenieTrack height;              /* 0xB0 */
    u8 padC8[0x140 - 0xC8];
    SimdVector forward;             /* 0x140 */
    u8 pad150[0x1C0 - 0x150];
    GenieAngleTrack side, bend;     /* 0x1C0: how far it leans */
    u8 pad1F8[0x200 - 0x1F8];
    GenieVectorTrack scale;         /* 0x200 */
    GenieTrack scaleY;              /* 0x240 */
    u8 pad258[0x260 - 0x258];
    GenieVectorTrack velocity;      /* 0x260 */
    GenieTrack velocityY;           /* 0x2A0 */
    u8 pad2B8[0x2C0 - 0x2B8];
    SimdVector pivot;               /* 0x2C0 */
    u8 pad2D0[0x2E0 - 0x2D0];
    SimdVector transform[4];        /* 0x2E0: matrix of the model */
    u8 pad320[0x324 - 0x320];
    GenieTrack shake;               /* 0x324 */
    u8 pad33C[0x340 - 0x33C];
    SimdVector joint[4];            /* 0x340: matrix that getMatrix gives out */
    SimdVector center;              /* 0x380 */
    f32 radius;                     /* 0x390 */
    u8 pad394[0x3A8 - 0x394];
    s32 f3A8;
    s32 mode;                       /* 0x3AC: 2 goes away, 3 to 5 wind up and burst, 8 was hit */
    s32 phase;                      /* 0x3B0 */
    f32 age, idle;                  /* 0x3B4 */
    f32 leaveTime;                  /* 0x3BC: seconds until it is gone */
    s32 ticks, burstTicks;          /* 0x3C0 */
    b8 visible;                     /* 0x3C8 */
    b8 updated;                     /* 0x3C9: update ran since the last preDraw */
    b8 f3CA;
    b8 hurried, resting;            /* 0x3CB */
    b8 enabled;                     /* 0x3CD */
    u8 pad3CE[0x3D0 - 0x3CE];
    s32 f3D0;
    s32 wait;                       /* 0x3D4 */
    u16 effects[2][2];              /* 0x3D8: handles */
    SimdVector ground;              /* 0x3E0 */
    SimdVector point;               /* 0x3F0 */
    s32 f400;
    s32 hitStop;                    /* 0x404: frames without moving after a hit */
    s32 delay;                      /* 0x408 */
    u8 pad40C[0x410 - 0x40C];
#ifdef __cplusplus
    GenieHits hits;                 /* 0x410 */
#else
    u8 hits[0x290];
#endif
    s32 f6A0;
    s32 frames;                     /* 0x6A4 */
    s32 pipe[2];                    /* 0x6A8: message pipe */
    SimdVector jumpTarget;          /* 0x6B0 */
    SimdVector f6C0;
#ifdef __cplusplus

    genieEntity(void *owner, u8 mode);
    virtual ~genieEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} genieEntity;
#endif
                                 /* 0x6D0 */

#endif
