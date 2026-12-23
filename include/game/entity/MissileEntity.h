#ifndef GAME_ENTITY_MISSILEENTITY_H
#define GAME_ENTITY_MISSILEENTITY_H

#include "game/entity.h"

/* One record of the table "w_missile.exdb". */
struct MissileEntityParams {
    u8 pad00[0x40];
    u128 hitKind;               /* 0x40 */
    u8 pad50[0x10];
    simd::Octaword hitEffect;   /* 0x60: also at a wall */
    simd::Octaword startEffect; /* 0x80 */
    simd::Octaword endEffect;   /* 0xA0: when its time is over or something hits it */
    simd::Octaword trailEffect; /* 0xC0 */
    simd::Octaword model;       /* 0xE0: or empty */
    simd::Octaword hitSound;    /* 0x100 */
    simd::Octaword startSound;  /* 0x120 */
    simd::Octaword endSound;    /* 0x140 */
    simd::Octaword flySound;    /* 0x160 */
    f32 radius;                 /* 0x180 */
    f32 power;                  /* 0x184 */
    f32 highDistance;           /* 0x188: further away than this it aims above the target ... */
    f32 goalSpeed;              /* 0x18C */
    f32 height;                 /* 0x190: ... by this */
    f32 spread;                 /* 0x194: degrees */
    f32 maxTime, minTime;       /* 0x198, 0x19C */
    f32 scale;                  /* 0x1A0 */
    f32 shapeRadius;            /* 0x1A4: others can hit it here, 0: nobody can */
    f32 range;                  /* 0x1A8: for func_00285EEC */
    f32 steering;               /* 0x1AC */
    f32 maxSpeed, minSpeed;     /* 0x1B0, 0x1B4 */
    u8 pad1B8[8];
};  /* 0x1C0 */

/* What query("weapon") gives to others: which shot this is and what happened to it last (func_00239494 writes the event). */
struct MissileEntityLink {
    s32 shot;               /* 2 */
    MissileEntityParams *params;
    u32 event;              /* 1: its time is over, 2: it hit an object, 3: it hit a wall, 4: it was hit */
    Entity *target;         /* what it hit */
    void *listener;         /* gets the events, or 0 (func_0023944C) */
};

/* A missile that steers to its target. */
struct MissileEntity : Entity {
    u8 pad58[8];
    simd::Vector location, previous;    /* 0x60, 0x70: now and in the last frame */
    simd::Vector goal;                  /* 0x80: where it flies to; follows the target */
    simd::Vector direction;             /* 0x90 */
    simd::Vector orientation;           /* 0xA0: quaternion */
    simd::Vector rotation[4];           /* 0xB0: the same as a matrix */
    MissileEntityParams *params;        /* 0xF0 */
    MissileEntityParams *ownParams;     /* 0xF4: a copy that others may change, made by the first query */
    MissileEntityLink link;             /* 0xF8 */
    Entity *target;                     /* 0x10C: handle (EntityHandle_construct) */
    s32 targetStamp;
    Entity *source;                     /* 0x114: handle; who fired it */
    s32 sourceStamp;
    f32 speed;                          /* 0x11C */
    f32 timeLeft;                       /* 0x120 */
    u8 pad124[4];
    s64 serial;                         /* 0x128 */
    bool hitWall;                       /* 0x130 */
    u8 pad131[0xF];
    simd::Vector wallNormal;            /* 0x140 */
    void *model;                        /* 0x150 */
    u16 trail[2];                       /* 0x154: handle of the trail effect */
    s32 sound;                          /* 0x158: the sound of the flight */
    u8 pad15C[4];

    MissileEntity();
    virtual ~MissileEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onKill();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};  /* 0x160 */

#endif
