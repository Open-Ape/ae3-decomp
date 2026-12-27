#ifndef GAME_ENTITY_FORCEENTITY_H
#define GAME_ENTITY_FORCEENTITY_H

#include "game/entity.h"

/* The virtual table is in the data of the game. */
#pragma interface

/* What the object is made from. 0x90 bytes. */
typedef struct ForceEntitySettings {
    SimdOctaword f00;
    SimdOctaword name;    /* 0x20 */
    SimdOctaword kind;    /* 0x40: "water", "snow" or another */
    SimdOctaword path;    /* 0x60: name of the motion that gives the path */
    f32 width, height;      /* 0x80 */
    f32 force;              /* 0x88: the player moves by this part of the way to the next segment in each frame */
    f32 step;               /* 0x8C: time between two points of the path */
} ForceEntitySettings;

/* A box between two points of the path. 0xB0 bytes. */
typedef struct ForceEntitySegment {
    SimdVector center, forward, up, side;
    f32 length;             /* 0x40 */
    f32 lengthScale;        /* 0x44 */
    f32 width, height;      /* 0x48 */
    f32 time;               /* 0x50: of its center on the path */
    f32 step;               /* 0x54 */
    s32 index;              /* 0x58 */
    u8 pad5C[4];
    SimdVector axes[4];   /* 0x60: matrix */
    SimdVector touch;     /* 0xA0: where the player touches it */
} ForceEntitySegment;

/* A list of the numbers of segments (std::list<int>). */
typedef struct ForceEntityTouched {
    void *node;
} ForceEntityTouched;

typedef struct ForceEntityFlake {
    SimdVector position, direction;
} ForceEntityFlake;

/* A stream along a path that pushes the player: water, snow. 0x120 bytes. */
#ifdef __cplusplus
struct ForceEntity : Entity {
#else
typedef struct ForceEntity {
    ENTITY_FIELDS
#endif
    s32 firstShape;                     /* 0x58: 100; the shape of a segment has this number plus its index */
    ForceEntitySegment **segments, **segmentsEnd, **segmentsLimit; /* 0x5C */
    ForceEntityTouched touched;         /* 0x68: segments that the player touches in this frame */
    u8 pad6C[0x70 - 0x6C];
    ForceEntitySettings settings;       /* 0x70 */
    void *motion;                       /* 0x100: from settings.path */
    void **path;                        /* 0x104: samples motion */
    void *states;                       /* 0x108: state machine, VWater or VSnow */
    ForceEntityFlake *flakes, *flakesEnd, *flakesLimit; /* 0x10C: new ones of this frame, for "snow" */
    s32 frames;                         /* 0x118 */
    u8 pad11C[0x120 - 0x11C];
#ifdef __cplusplus

    ForceEntity();
    virtual ~ForceEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} ForceEntity;
#endif

#endif
