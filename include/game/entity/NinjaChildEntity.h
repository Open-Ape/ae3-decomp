#ifndef GAME_ENTITY_NINJACHILDENTITY_H
#define GAME_ENTITY_NINJACHILDENTITY_H

#include "game/entity.h"

struct NinjaChildVectorTrack {
    f32 time, duration;
    s32 curve, padC;
    simd::Vector value, start, end;
};

struct NinjaChildTrack {
    f32 time, duration;
    s32 curve;
    f32 value, start, end;
};

struct NinjaChildRange {
    f32 value, start, end;
};

struct NinjaChildAngleTrack {
    f32 time, duration;
    f32 (*curve)(f32);
    f32 fC;
    NinjaChildRange range;
};

/* One of the two helpers at the sides of the player in the ninja costume. */
struct NinjaChildEntity : Entity {
    void *owner;                        /* 0x58: holds both helpers and the player */
    void *model;                        /* 0x5C */
    NinjaChildVectorTrack path;         /* 0x60: where it is, without the height */
    NinjaChildTrack height;             /* 0xA0 */
    u8 padB8[0x120 - 0xB8];
    simd::Vector tilt;                  /* 0x120 */
    u8 pad130[0x1B0 - 0x130];
    NinjaChildAngleTrack side, bend;    /* 0x1B0: how far it leans, the same as the player */
    u8 pad1E8[0x250 - 0x1E8];
    NinjaChildVectorTrack velocity;     /* 0x250 */
    NinjaChildTrack velocityY;          /* 0x290 */
    u8 pad2A8[0x2D0 - 0x2A8];
    simd::Vector transform[4];          /* 0x2D0: matrix of the model */
    u8 pad310[0x330 - 0x310];
    void *items[2];                     /* 0x330 */
    u8 pad338[8];
    void *tracks[2];                    /* 0x340 */
    u8 pad348[0x354 - 0x348];
    s32 mode;                           /* 0x354 */
    s32 index;                          /* 0x358: which of the two */
    f32 time;                           /* 0x35C */
    s32 wait;                           /* 0x360: frames until it appears */
    s32 warning;                        /* 0x364: frames it blinks */
    s64 serial;                         /* 0x368 */
    s32 lives;                          /* 0x370: hits it can still take, up to 3 */
    f32 safeTime;                       /* 0x374: seconds without new hits */
    bool f378;
    u8 pad379[7];
    simd::Vector target;                /* 0x380 */
    u8 pad390[0x10];
    s32 delay;                          /* 0x3A0 */
    u8 pad3A4[0xC];

    NinjaChildEntity(void *owner, s32 index, u128 position, bool right);
    virtual ~NinjaChildEntity() throw();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void update();
};                                      /* 0x3B0 */

#endif
