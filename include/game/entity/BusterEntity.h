#ifndef GAME_ENTITY_BUSTERENTITY_H
#define GAME_ENTITY_BUSTERENTITY_H

#include "game/entity.h"

typedef struct BusterVectorTrack {
    f32 time, duration;
    s32 curve, padC;
    SimdVector value, start, end;
} BusterVectorTrack;

typedef struct BusterTrack {
    f32 time, duration;
    s32 curve;
    f32 value, start, end;
} BusterTrack;

/* The model as ModelNode_construct makes it. */
typedef struct BusterModel {
    void *model;
    void *player;               /* 0x04: plays its animations */
    u8 pad08[8];
    b8 visible;               /* 0x10 */
    f32 remaining, rate, amount; /* 0x14 */
    u8 pad20[8];
    f32 width, height;          /* 0x28 */
    u8 pad30[8];
} BusterModel;

/* The buster: flies forward from the player, stops at the first wall. If it finds a target it puts the player there. */
#ifdef __cplusplus
struct BusterEntity : Entity {
#else
typedef struct BusterEntity {
    ENTITY_FIELDS
#endif
    BusterModel model;          /* 0x58 */
    BusterVectorTrack path;     /* 0x90: where it is, without the height */
    BusterTrack height;         /* 0xD0 */
    u8 padE8[0xF0 - 0xE8];
    SimdVector direction;       /* 0xF0 */
    f32 distance;               /* 0x100 */
    f32 time;                   /* 0x104: seconds left */
    f32 duration;               /* 0x108: seconds of the whole flight */
    b8 stopped, fading;         /* 0x10C */
    b8 found;                   /* 0x10E: has a target */
    u8 pad10F[0x110 - 0x10F];
    s32 countdown;              /* 0x110: frames until it goes away after it found a target */
    void *owner;                /* 0x114 */
    u8 pad118[0x120 - 0x118];
#ifdef __cplusplus

    BusterEntity(s32 owner, const simd::Octaword *model, u128 position, u128 direction, const char *effect, f32 distance,
                 f32 scale);
    virtual ~BusterEntity() throw();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} BusterEntity;
#endif
                             /* 0x120 */

#endif
