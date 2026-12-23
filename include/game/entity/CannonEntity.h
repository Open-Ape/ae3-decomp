#ifndef GAME_ENTITY_CANNONENTITY_H
#define GAME_ENTITY_CANNONENTITY_H

#include "game/entity.h"

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct CannonEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from. 0x2A0 bytes. */
struct CannonEntitySettings {
    simd::Octaword f000;
    simd::Octaword name;        /* 0x020 */
    simd::Octaword place;       /* 0x040: name of its transform */
    f32 radius;                 /* 0x060 */
    u8 pad064[0x70 - 0x64];
    simd::Octaword areas[6];    /* 0x070: names of the transforms, or empty */
    simd::Octaword targets[6];  /* 0x130 */
    f32 pitch;                  /* 0x1F0 */
    u8 pad1F4[0x2A0 - 0x1F4];
};

/* A cannon that turns to one of up to six targets. 0xA00 bytes. */
struct CannonEntity : Entity {
    u8 pad58[0x60 - 0x58];
    CannonEntitySettings settings;      /* 0x60 */
    s32 frames;                         /* 0x300 */
    f32 time;                           /* 0x304 */
    CannonEntityTransform transform;    /* 0x310 */
    CannonEntityTransform body;         /* 0x380: turns by yaw */
    CannonEntityTransform barrel;       /* 0x3F0: turns by pitch */
    f32 f460;
    f32 yaw, pitch;                     /* 0x464 */
    simd::Vector f470;
    void *states;                       /* 0x480: state machine, AimingState at first */
    bool touched;                       /* 0x484 */
    bool hasTarget[6];                  /* 0x485 */
    CannonEntityTransform targets[6];   /* 0x490 */
    bool hasArea[6];                    /* 0x730 */
    CannonEntityTransform areas[6];     /* 0x740: the player in one of them selects the target */
    u32 target;                         /* 0x9E0: -1 for none */
    void *standModel, *bodyModel, *barrelModel; /* 0x9E4 */
    f32 barrelTime;                     /* 0x9F0: time of the animation of barrelModel */
    bool anyTarget;                     /* 0x9F4 */

    CannonEntity();
    virtual ~CannonEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};

#endif
