#ifndef GAME_ENTITY_HUGESPECTERENTITY_H
#define GAME_ENTITY_HUGESPECTERENTITY_H

#include "game/entity.h"

/* The virtual table is in the data of the game. */
#pragma interface

/* What the object is made from. 0x100 bytes. */
struct HugeSpecterEntitySettings {
    simd::Octaword name;
    simd::Octaword place;               /* 0x20: name of its transform */
    simd::Octaword secondModel;         /* 0x40 */
    simd::Octaword firstModel;          /* 0x60 */
    simd::Octaword secondAnimation;     /* 0x80 */
    simd::Octaword fA0;
    simd::Octaword thirdModel;          /* 0xC0 */
    simd::Octaword thirdAnimation;      /* 0xE0 */
};

/* A huge Specter that turns to the player, chops with its hand and shoots a laser. 0x200 bytes. */
struct HugeSpecterEntity : Entity {
    u8 pad58[0x60 - 0x58];
    HugeSpecterEntitySettings settings;         /* 0x60 */
    void **models, **modelsEnd, **modelsLimit;  /* 0x160 */
    void *firstModel, *secondModel, *thirdModel; /* 0x16C */
    f32 yaw;                                    /* 0x178 */
    f32 turnSpeed;                              /* 0x17C: goal of yawSpeed */
    f32 goalYaw;                                /* 0x180 */
    f32 yawSpeed;                               /* 0x184 */
    void **turnStates;                          /* 0x188: state machine, IdleState at first */
    bool turned;                                /* 0x18C: yaw has come to goalYaw */
    void **states;                              /* 0x190: state machine, GDownChop at first */
    s32 messages[2];                            /* 0x194: query("MessagePipe") */
    f32 lift;                                   /* 0x19C: goes up during GUpLaser */
    f32 spin;                                   /* 0x1A0: added to yaw in each frame */
    simd::Vector sway;                          /* 0x1B0: offset from its place */
    simd::Vector swayAngles;                    /* 0x1C0 */
    simd::Vector swayStep;                      /* 0x1D0: added to swayAngles in each frame */
    simd::Vector swayWidth;                     /* 0x1E0 */
    f32 wave;                                   /* 0x1F0: angle of the move up and down */

    HugeSpecterEntity();
    virtual ~HugeSpecterEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void update();
};

#endif
