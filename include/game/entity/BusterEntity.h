#ifndef GAME_ENTITY_BUSTERENTITY_H
#define GAME_ENTITY_BUSTERENTITY_H

#include "game/entity.h"

struct BusterVectorTrack {
    f32 time, duration;
    s32 curve, padC;
    simd::Vector value, start, end;
};

struct BusterTrack {
    f32 time, duration;
    s32 curve;
    f32 value, start, end;
};

/* The model as func_0033A08C makes it. */
struct BusterModel {
    void *model;
    void *player;               /* 0x04: plays its animations */
    u8 pad08[8];
    bool visible;               /* 0x10 */
    f32 remaining, rate, amount; /* 0x14 */
    u8 pad20[8];
    f32 width, height;          /* 0x28 */
    u8 pad30[8];
};

/* The buster: flies forward from the player, stops at the first wall. If it finds a target it puts the player there. */
struct BusterEntity : Entity {
    BusterModel model;          /* 0x58 */
    BusterVectorTrack path;     /* 0x90: where it is, without the height */
    BusterTrack height;         /* 0xD0 */
    u8 padE8[8];
    simd::Vector direction;     /* 0xF0 */
    f32 distance;               /* 0x100 */
    f32 time;                   /* 0x104: seconds left */
    f32 duration;               /* 0x108: seconds of the whole flight */
    bool stopped, fading;       /* 0x10C */
    bool found;                 /* 0x10E: has a target */
    s32 countdown;              /* 0x110: frames until it goes away after it found a target */
    void *owner;                /* 0x114 */

    BusterEntity(s32 owner, const simd::Octaword *model, u128 position, u128 direction, const char *effect, f32 distance,
                 f32 scale);
    virtual ~BusterEntity() throw();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};                              /* 0x120 */

#endif
