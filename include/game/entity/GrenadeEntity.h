#ifndef GAME_ENTITY_GRENADEENTITY_H
#define GAME_ENTITY_GRENADEENTITY_H

#include "game/entity.h"

/* One record of the table "w_grenade.exdb". */
struct GrenadeEntityParams {
    u8 pad00[0x40];
    u128 hitKind;               /* 0x40 */
    u8 pad50[0x10];
    simd::Octaword trailEffect; /* 0x60 */
    simd::Octaword blastEffect; /* 0x80 */
    simd::Octaword struckEffect;    /* 0xA0: something hits it */
    simd::Octaword motion;      /* 0xC0: motion of the model, or empty */
    simd::Octaword bone;        /* 0xE0: the trail effect is at this bone */
    char model[0x20];           /* 0x100 */
    u8 pad120[0x40];
    simd::Octaword blastSound;  /* 0x160 */
    simd::Octaword struckSound; /* 0x180 */
    f32 wallRadius;             /* 0x1A0 */
    f32 power;                  /* 0x1A4 */
    f32 blastRadius;            /* 0x1A8 */
    f32 lifetime;               /* 0x1AC */
    f32 arcHeight, arcTime;     /* 0x1B0, 0x1B4: height of the arc and the time to its top */
    f32 volume;                 /* 0x1B8: for func_0020C0F8 while it blinks */
    f32 bounce;                 /* 0x1BC: the part of the speed that stays */
    f32 scale;                  /* 0x1C0 */
    f32 shapeRadius;            /* 0x1C4: others can hit it here */
    f32 range;                  /* 0x1C8: for func_00285EEC */
    u8 pad1CC[4];
};  /* 0x1D0 */

/* What query("weapon") gives to others: which shot this is and what happened to it last (func_00239494 writes the event). */
struct GrenadeEntityLink {
    s32 shot;               /* 3 */
    GrenadeEntityParams *params;
    u32 event;              /* 1: its time is over, 2: it hit an object, 3: it hit a wall, 4: it was hit */
    Entity *target;         /* what it hit */
    void *listener;         /* gets the events, or 0 (func_0023944C) */
};

/* A thrown grenade: flies in an arc, bounces, and explodes when its time is over. */
struct GrenadeEntity : Entity {
    u8 pad58[8];
    simd::Vector location, previous;    /* 0x60, 0x70: now and in the last frame */
    simd::Vector velocity;              /* 0x80 */
    simd::Vector acceleration;          /* 0x90 */
    simd::Vector goal;                  /* 0xA0: where it was thrown to */
    simd::Vector rotation;              /* 0xB0: quaternion */
    simd::Vector turn;                  /* 0xC0: axis across the flight, w: a random angle */
    f32 timeLeft;                       /* 0xD0 */
    GrenadeEntityParams *params;        /* 0xD4 */
    GrenadeEntityParams *ownParams;     /* 0xD8: a copy that others may change, made by the first query */
    GrenadeEntityLink link;             /* 0xDC */
    s64 serial;                         /* 0xF0 */
    bool stopped;                       /* 0xF8: it lies still */
    u8 padF9[3];
    void *model;                        /* 0xFC */
    u16 trail[2];                       /* 0x100: handle of the trail effect */
    u8 pad104[0xC];

    GrenadeEntity();
    virtual ~GrenadeEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onKill();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};  /* 0x110 */

#endif
