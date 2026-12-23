#ifndef GAME_ENTITY_BANANATRAPENTITY_H
#define GAME_ENTITY_BANANATRAPENTITY_H

#include "game/entity.h"

/* One record of the table "w_bananaTrap.exdb". */
struct BananaTrapEntityParams {
    u8 pad00[0x40];
    simd::Octaword hitEffect;   /* 0x40 */
    simd::Octaword startEffect; /* 0x60 */
    u8 pad80[0x80];
    simd::Octaword hitSound;    /* 0x100 */
    simd::Octaword startSound;  /* 0x120 */
    u8 pad140[0x40];
    f32 maxSpeed, minSpeed;     /* 0x180, 0x184 */
    f32 spread;                 /* 0x188: radians to both sides */
    f32 maxLift, minLift;       /* 0x18C, 0x190: speed upwards */
    f32 radius;                 /* 0x194 */
    f32 gravity;                /* 0x198 */
    f32 lifetime;               /* 0x19C */
    f32 scale;                  /* 0x1A0 */
    f32 range;                  /* 0x1A4: for func_00285EEC */
    u8 pad1A8[8];
};  /* 0x1B0 */

/* What query("weapon") gives to others: which shot this is and what happened to it last (func_00239494 writes the event). */
struct BananaTrapEntityLink {
    s32 shot;               /* 4 */
    BananaTrapEntityParams *params;
    u32 event;              /* 1: its time is over, 2: it hit an object, 3: it hit a wall, 4: it was hit */
    Entity *target;         /* what it hit */
    void *listener;         /* gets the events, or 0 (func_0023944C) */
};

/* A thrown banana skin: falls, lies on the ground, and the player slips on it. */
struct BananaTrapEntity : Entity {
    const void *listenerTable;          /* 0x58: table of a second base class; the model gets its address */
    u8 pad5C[4];
    simd::Vector location;              /* 0x60 */
    simd::Vector velocity;              /* 0x70 */
    simd::Vector acceleration;          /* 0x80 */
    BananaTrapEntityParams *params;     /* 0x90 */
    BananaTrapEntityParams *ownParams;  /* 0x94: a copy that others may change, made by the first query */
    BananaTrapEntityLink link;          /* 0x98 */
    u8 padAC[4];
    simd::Vector rotation[4];           /* 0xB0: matrix */
    Entity *source;                     /* 0xF0: who threw it */
    u8 padF4[4];
    void *model;                        /* 0xF8: the object of its model (func_00275460) */
    bool finished;                      /* 0xFC: remove it at the next update */
    u8 padFD[3];
    f32 timeLeft, lifetime;             /* 0x100, 0x104 */
    u8 pad108[8];
    s32 blinkFrames;                    /* 0x110: it blinks in the second half of its life */
    u8 pad114[4];
    s32 phase;                          /* 0x118: 0 falls, 1 lies on the ground, 2 the player slipped on it */
    u8 pad11C[4];
    s64 serial;                         /* 0x120 */
    u8 pad128[8];

    BananaTrapEntity();
    virtual ~BananaTrapEntity() throw();
    virtual void *query(u128 part);
    virtual void onKill();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
    virtual void virtual_2C();   /* 0x2C: ends it at the next update */
};  /* 0x130 */

#endif
