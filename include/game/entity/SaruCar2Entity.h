#ifndef GAME_ENTITY_SARUCAR2ENTITY_H
#define GAME_ENTITY_SARUCAR2ENTITY_H

#include "game/entity.h"

/* What the object is made from. 0x140 bytes. */
typedef struct SaruCar2EntitySettings {
    SimdOctaword f000;
    SimdOctaword name;            /* 0x020 */
    SimdOctaword model;           /* 0x040 */
    SimdOctaword animation;       /* 0x060 */
    SimdOctaword path;            /* 0x080 */
    u8 pad0A0[0xC0 - 0xA0];
    f32 start;                      /* 0x0C0: where on the path it starts, in seconds */
    u8 pad0C4[0xD0 - 0xC4];
    SimdOctaword transmitterName; /* 0x0D0: or empty */
    SimdOctaword jumpTrigger;     /* 0x0F0: while the trigger of this object is on, the car flies back to the path */
    u8 pad110[0x118 - 0x110];
    s32 f118;
    u8 pad11C[0x140 - 0x11C];
} SaruCar2EntitySettings;

/* A part of the car that turns and jumps on its own. */
typedef struct SaruCar2EntityWheel {
    u8 data[0x210];
} SaruCar2EntityWheel;

/* A part with its own table. */
typedef struct SaruCar2EntityTarget {
    const void *vtable;
    SimdVector f10;
    s32 f20, f24;
    f32 f28, f2C;
    s32 f30, f34;
} SaruCar2EntityTarget;

/* A monkey in a car that drives along a path. */
#ifdef __cplusplus
struct SaruCar2Entity : Entity {
#else
typedef struct SaruCar2Entity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SaruCar2EntitySettings settings;    /* 0x060 */
    void **modelsBegin, **modelsEnd, **modelsLimit; /* 0x1A0: vector of the models */
    f32 pathTime;                       /* 0x1AC: seconds along the path */
    f32 f1B0;
    void *path;                         /* 0x1B4 */
    void *model;                        /* 0x1B8 */
    s32 f1BC;
    u8 transmitter[0x80];               /* 0x1C0: query("InfTransmitter") */
    SimdVector transform[4];            /* 0x240: where the path puts it */
    f32 duration;                       /* 0x280: of the path */
    u8 pad284[0x290 - 0x284];
    SimdVector ground;                  /* 0x290: the floor below it */
    SimdVector drawPosition;            /* 0x2A0: of the model */
    SimdVector velocity;                /* 0x2B0 */
    b8 groundKnown;                     /* 0x2C0: interact sets it; only then gravity moves the car */
    SimdVector *pointsBegin, *pointsEnd, *pointsLimit;      /* 0x2C4: the path as points, one for each 0.2 seconds */
    s32 f2D0;
    f32 f2D4;
    s32 f2D8, f2DC;
    void *f2E0;                         /* freed with the object */
    s32 f2E4;
    f32 yaw;                            /* 0x2E8 */
    f32 f2EC;
    SaruCar2EntityWheel wheels[4];      /* 0x2F0 */
    SimdVector lastPosition;            /* 0xB30: of the last preDraw */
    SimdVector movement;                /* 0xB40 */
    f32 speed;                          /* 0xB50: length of movement */
    void *bones;                        /* 0xB54: of the model */
    s32 lampMark;                       /* 0xB58: number of the bone "mark_lamp" */
    s16 fB5C, fB5E;
    f32 fB60;
    u8 padB64[0xB70 - 0xB64];
    SimdOctaword fB70;
    f32 hitTime;                        /* 0xB90: since the last hit */
    b8 hit;                             /* 0xB94 */
    s32 fB98;
    f32 hitTurn;                        /* 0xB9C: angle that preDraw adds to the model */
    f32 fBA0;
    s32 hitShape;                       /* 0xBA4: the shape of the last hit */
    s32 updates;                        /* 0xBA8 */
    s32 fBAC;                           /* settings.f118 at first */
    SaruCar2EntityTarget target;        /* 0xBB0 */
    b8 fBF0;
    s16 fBF2, fBF4;
    f32 fBF8;
    s32 fBFC[2];
    b8 active;                          /* 0xC04: hits count only while it is set */
    f32 fC08;
    b8 fC0C;
    u8 padC0D[0xC10 - 0xC0D];
    s32 fC10;
    s32 fC14;                           /* query("iMonkeyCar") */
    s32 leftMark, rightMark;            /* 0xC18: numbers of the bones "mark_tl" and "mark_tr" */
    s32 fC20;
    s16 fC24[4];
    u8 padC2C[0xC30 - 0xC2C];
#ifdef __cplusplus

    SaruCar2Entity();
    virtual ~SaruCar2Entity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} SaruCar2Entity;
#endif

#endif
