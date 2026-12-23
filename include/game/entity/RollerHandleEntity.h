#ifndef GAME_ENTITY_ROLLERHANDLEENTITY_H
#define GAME_ENTITY_ROLLERHANDLEENTITY_H

#include "game/entity.h"

struct Model;

/* What query("Trigger") returns: a switch with its own table. */
struct RollerHandleEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 amount;
    bool next;              /* preDraw copies it to on */
};

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct RollerHandleEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* The last hits, to count each blow once (func_0044BE58). */
struct RollerHandleEntityHits {
    Hit entries[8];
    s32 next;
};

/* A handle that turns when it is hit: each hit adds to the speed, friction takes it away again. */
struct RollerHandleEntity : Entity {
    void *states;                       /* 0x058: state machine */
    RollerHandleEntityTrigger trigger;  /* 0x05C: amount is angle / largest angle, 0 to 1 */
    Model *model;                       /* 0x074 */
    u8 pad78[8];
    simd::Octaword animation;           /* 0x080 */
    simd::Vector placement[4];          /* 0x0A0: matrix of the place where it was made */
    f32 animationTime;                  /* 0x0E0 */
    bool touched;                       /* 0x0E4: by the player */
    bool hit;                           /* 0x0E5 */
    f32 f0E8;
    simd::Vector origin;                /* 0x0F0: position where it was made */
    f32 angle;                          /* 0x100: 0 to "roller.max_dir" */
    f32 speed;                          /* 0x104: angle per second */
    Model *secondModel;                 /* 0x108: does not turn, or 0 */
    RollerHandleEntityTransform transform; /* 0x110 */
    f32 hitTime;                        /* 0x180: since the last hit */
    f32 push;                           /* 0x184: how much speed a hit gives */
    f32 friction;                       /* 0x188: speed lost per second */
    simd::Octaword parentPoint;         /* 0x190 */
    simd::Octaword parent;              /* 0x1B0: another object that carries it, or empty */
    simd::Vector world[4];              /* 0x1D0 */
    simd::Vector hitPosition;           /* 0x210 */
    RollerHandleEntityHits hits;        /* 0x220 */
    simd::Vector secondMatrix[4];       /* 0x4B0 */
    f32 boostTime;                      /* 0x4F0: counts down after a hit, it turns faster until then */
    s32 stopFrames;                     /* 0x4F4: the angle stays the same until it is 0 */
    f32 soundAngles[2];                 /* 0x4F8: passing one of them plays "roller.se_roll" */
    s32 soundCount;                     /* 0x500 */
    s32 sound;                          /* 0x504 */

    RollerHandleEntity();
    virtual ~RollerHandleEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void update();
};                                      /* 0x510 */

#endif
