#ifndef GAME_ENTITY_ROLLERHANDLEENTITY_H
#define GAME_ENTITY_ROLLERHANDLEENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

struct Model;

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct RollerHandleEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} RollerHandleEntityTransform;

#ifdef __cplusplus
/* The last hits, to count each blow once (boss_HitHistory_isNew). */
struct RollerHandleEntityHits {
    Hit entries[8];
    s32 next;
};
#endif

/* A handle that turns when it is hit: each hit adds to the speed, friction takes it away again. */
#ifdef __cplusplus
struct RollerHandleEntity : Entity {
#else
typedef struct RollerHandleEntity {
    ENTITY_FIELDS
#endif
    void *states;                       /* 0x058: state machine */
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x05C: value is angle / largest angle, 0 to 1 */
#else
    u8 trigger[0x18];
#endif
    struct Model *model;                       /* 0x074 */
    u8 pad78[0x80 - 0x78];
    SimdOctaword animation;             /* 0x080 */
    SimdVector placement[4];            /* 0x0A0: matrix of the place where it was made */
    f32 animationTime;                  /* 0x0E0 */
    b8 touched;                         /* 0x0E4: by the player */
    b8 hit;                             /* 0x0E5 */
    f32 f0E8;
    u8 padEC[0xF0 - 0xEC];
    SimdVector origin;                  /* 0x0F0: position where it was made */
    f32 angle;                          /* 0x100: 0 to "roller.max_dir" */
    f32 speed;                          /* 0x104: angle per second */
    struct Model *secondModel;                 /* 0x108: does not turn, or 0 */
    u8 pad10C[0x110 - 0x10C];
    RollerHandleEntityTransform transform; /* 0x110 */
    f32 hitTime;                        /* 0x180: since the last hit */
    f32 push;                           /* 0x184: how much speed a hit gives */
    f32 friction;                       /* 0x188: speed lost per second */
    u8 pad18C[0x190 - 0x18C];
    SimdOctaword parentPoint;           /* 0x190 */
    SimdOctaword parent;                /* 0x1B0: another object that carries it, or empty */
    SimdVector world[4];                /* 0x1D0 */
    SimdVector hitPosition;             /* 0x210 */
#ifdef __cplusplus
    RollerHandleEntityHits hits;        /* 0x220 */
#else
    u8 hits[0x290];
#endif
    SimdVector secondMatrix[4];         /* 0x4B0 */
    f32 boostTime;                      /* 0x4F0: counts down after a hit, it turns faster until then */
    s32 stopFrames;                     /* 0x4F4: the angle stays the same until it is 0 */
    f32 soundAngles[2];                 /* 0x4F8: passing one of them plays "roller.se_roll" */
    s32 soundCount;                     /* 0x500 */
    s32 sound;                          /* 0x504 */
    u8 pad508[0x510 - 0x508];
#ifdef __cplusplus

    RollerHandleEntity();
    virtual ~RollerHandleEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void update();
};
#else
} RollerHandleEntity;
#endif
                                     /* 0x510 */

#endif
