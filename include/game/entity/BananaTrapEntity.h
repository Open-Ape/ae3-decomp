#ifndef GAME_ENTITY_BANANATRAPENTITY_H
#define GAME_ENTITY_BANANATRAPENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* One record of the table "w_bananaTrap.exdb". */
typedef struct BananaTrapEntityParams {
    u8 pad00[0x40];
    SimdOctaword hitEffect;   /* 0x40 */
    SimdOctaword startEffect; /* 0x60 */
    u8 pad80[0x80];
    SimdOctaword hitSound;    /* 0x100 */
    SimdOctaword startSound;  /* 0x120 */
    u8 pad140[0x40];
    f32 maxSpeed, minSpeed;     /* 0x180, 0x184 */
    f32 spread;                 /* 0x188: radians to both sides */
    f32 maxLift, minLift;       /* 0x18C, 0x190: speed upwards */
    f32 radius;                 /* 0x194 */
    f32 gravity;                /* 0x198 */
    f32 lifetime;               /* 0x19C */
    f32 scale;                  /* 0x1A0 */
    f32 range;                  /* 0x1A4: for shadow_addBelow */
    u8 pad1A8[8];
} BananaTrapEntityParams;  /* 0x1B0 */

/* A thrown banana skin: falls, lies on the ground, and the player slips on it. */
#ifdef __cplusplus
struct BananaTrapEntity : Entity {
#else
typedef struct BananaTrapEntity {
    ENTITY_FIELDS
#endif
    const void *listenerTable;          /* 0x58: table of a second base class; the model gets its address */
    u8 pad5C[0x60 - 0x5C];
    SimdVector location;                /* 0x60 */
    SimdVector velocity;                /* 0x70 */
    SimdVector acceleration;            /* 0x80 */
    BananaTrapEntityParams *params;     /* 0x90 */
    BananaTrapEntityParams *ownParams;  /* 0x94: a copy that others may change, made by the first query */
#ifdef __cplusplus
    WeaponPart link;                    /* 0x98 */
#else
    u8 link[0x14];
#endif
    u8 padAC[0xB0 - 0xAC];
    SimdVector rotation[4];             /* 0xB0: matrix */
    Entity *source;                     /* 0xF0: who threw it */
    u8 padF4[0xF8 - 0xF4];
    void *model;                        /* 0xF8: the object of its model (Puppet_construct) */
    b8 finished;                        /* 0xFC: remove it at the next update */
    u8 padFD[0x100 - 0xFD];
    f32 timeLeft, lifetime;             /* 0x100, 0x104 */
    u8 pad108[0x110 - 0x108];
    s32 blinkFrames;                    /* 0x110: it blinks in the second half of its life */
    u8 pad114[0x118 - 0x114];
    s32 phase;                          /* 0x118: 0 falls, 1 lies on the ground, 2 the player slipped on it */
    u8 pad11C[0x120 - 0x11C];
    s64 serial;                         /* 0x120 */
    u8 pad128[0x130 - 0x128];
#ifdef __cplusplus

    BananaTrapEntity();
    virtual ~BananaTrapEntity() throw();
    virtual void *query(u128 part);
    virtual void onKill();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
    virtual void virtual_2C();   /* 0x2C: ends it at the next update */
};
#else
} BananaTrapEntity;
#endif
 /* 0x130 */

#endif
