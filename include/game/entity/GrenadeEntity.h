#ifndef GAME_ENTITY_GRENADEENTITY_H
#define GAME_ENTITY_GRENADEENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* One record of the table "w_grenade.exdb". */
typedef struct GrenadeEntityParams {
    u8 pad00[0x40];
    u128 hitKind;               /* 0x40 */
    u8 pad50[0x10];
    SimdOctaword trailEffect; /* 0x60 */
    SimdOctaword blastEffect; /* 0x80 */
    SimdOctaword struckEffect;    /* 0xA0: something hits it */
    SimdOctaword motion;      /* 0xC0: motion of the model, or empty */
    SimdOctaword bone;        /* 0xE0: the trail effect is at this bone */
    char model[0x20];           /* 0x100 */
    u8 pad120[0x40];
    SimdOctaword blastSound;  /* 0x160 */
    SimdOctaword struckSound; /* 0x180 */
    f32 wallRadius;             /* 0x1A0 */
    f32 power;                  /* 0x1A4 */
    f32 blastRadius;            /* 0x1A8 */
    f32 lifetime;               /* 0x1AC */
    f32 arcHeight, arcTime;     /* 0x1B0, 0x1B4: height of the arc and the time to its top */
    f32 volume;                 /* 0x1B8: for cameras_shake while it blinks */
    f32 bounce;                 /* 0x1BC: the part of the speed that stays */
    f32 scale;                  /* 0x1C0 */
    f32 shapeRadius;            /* 0x1C4: others can hit it here */
    f32 range;                  /* 0x1C8: for shadow_addBelow */
    u8 pad1CC[4];
} GrenadeEntityParams;  /* 0x1D0 */

/* A thrown grenade: flies in an arc, bounces, and explodes when its time is over. */
#ifdef __cplusplus
struct GrenadeEntity : Entity {
#else
typedef struct GrenadeEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SimdVector location, previous;      /* 0x60, 0x70: now and in the last frame */
    SimdVector velocity;                /* 0x80 */
    SimdVector acceleration;            /* 0x90 */
    SimdVector goal;                    /* 0xA0: where it was thrown to */
    SimdVector rotation;                /* 0xB0: quaternion */
    SimdVector turn;                    /* 0xC0: axis across the flight, w: a random angle */
    f32 timeLeft;                       /* 0xD0 */
    GrenadeEntityParams *params;        /* 0xD4 */
    GrenadeEntityParams *ownParams;     /* 0xD8: a copy that others may change, made by the first query */
#ifdef __cplusplus
    WeaponPart link;                    /* 0xDC */
#else
    u8 link[0x14];
#endif
    s64 serial;                         /* 0xF0 */
    b8 stopped;                         /* 0xF8: it lies still */
    void *model;                        /* 0xFC */
    u16 trail[2];                       /* 0x100: handle of the trail effect */
    u8 pad104[0x110 - 0x104];
#ifdef __cplusplus

    GrenadeEntity();
    virtual ~GrenadeEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onKill();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} GrenadeEntity;
#endif
 /* 0x110 */

#endif
