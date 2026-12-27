#ifndef GAME_ENTITY_MISSILEENTITY_H
#define GAME_ENTITY_MISSILEENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* One record of the table "w_missile.exdb". */
typedef struct MissileEntityParams {
    u8 pad00[0x40];
    u128 hitKind;               /* 0x40 */
    u8 pad50[0x10];
    SimdOctaword hitEffect;   /* 0x60: also at a wall */
    SimdOctaword startEffect; /* 0x80 */
    SimdOctaword endEffect;   /* 0xA0: when its time is over or something hits it */
    SimdOctaword trailEffect; /* 0xC0 */
    SimdOctaword model;       /* 0xE0: or empty */
    SimdOctaword hitSound;    /* 0x100 */
    SimdOctaword startSound;  /* 0x120 */
    SimdOctaword endSound;    /* 0x140 */
    SimdOctaword flySound;    /* 0x160 */
    f32 radius;                 /* 0x180 */
    f32 power;                  /* 0x184 */
    f32 highDistance;           /* 0x188: further away than this it aims above the target ... */
    f32 goalSpeed;              /* 0x18C */
    f32 height;                 /* 0x190: ... by this */
    f32 spread;                 /* 0x194: degrees */
    f32 maxTime, minTime;       /* 0x198, 0x19C */
    f32 scale;                  /* 0x1A0 */
    f32 shapeRadius;            /* 0x1A4: others can hit it here, 0: nobody can */
    f32 range;                  /* 0x1A8: for shadow_addBelow */
    f32 steering;               /* 0x1AC */
    f32 maxSpeed, minSpeed;     /* 0x1B0, 0x1B4 */
    u8 pad1B8[8];
} MissileEntityParams;  /* 0x1C0 */

/* A missile that steers to its target. */
#ifdef __cplusplus
struct MissileEntity : Entity {
#else
typedef struct MissileEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SimdVector location, previous;      /* 0x60, 0x70: now and in the last frame */
    SimdVector goal;                    /* 0x80: where it flies to; follows the target */
    SimdVector direction;               /* 0x90 */
    SimdVector orientation;             /* 0xA0: quaternion */
    SimdVector rotation[4];             /* 0xB0: the same as a matrix */
    MissileEntityParams *params;        /* 0xF0 */
    MissileEntityParams *ownParams;     /* 0xF4: a copy that others may change, made by the first query */
#ifdef __cplusplus
    WeaponPart link;                    /* 0xF8 */
#else
    u8 link[0x14];
#endif
    Entity *target;                     /* 0x10C: handle (EntityHandle_construct) */
    s32 targetStamp;
    Entity *source;                     /* 0x114: handle; who fired it */
    s32 sourceStamp;
    f32 speed;                          /* 0x11C */
    f32 timeLeft;                       /* 0x120 */
    u8 pad124[0x128 - 0x124];
    s64 serial;                         /* 0x128 */
    b8 hitWall;                         /* 0x130 */
    u8 pad131[0x140 - 0x131];
    SimdVector wallNormal;              /* 0x140 */
    void *model;                        /* 0x150 */
    u16 trail[2];                       /* 0x154: handle of the trail effect */
    s32 sound;                          /* 0x158: the sound of the flight */
    u8 pad15C[0x160 - 0x15C];
#ifdef __cplusplus

    MissileEntity();
    virtual ~MissileEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onKill();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} MissileEntity;
#endif
 /* 0x160 */

#endif
