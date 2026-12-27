#ifndef GAME_ENTITY_CANNONENTITY_H
#define GAME_ENTITY_CANNONENTITY_H

#include "game/entity.h"

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct CannonEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} CannonEntityTransform;

/* What the object is made from. 0x2A0 bytes. */
typedef struct CannonEntitySettings {
    SimdOctaword f000;
    SimdOctaword name;        /* 0x020 */
    SimdOctaword place;       /* 0x040: name of its transform */
    f32 radius;                 /* 0x060 */
    u8 pad064[0x70 - 0x64];
    SimdOctaword areas[6];    /* 0x070: names of the transforms, or empty */
    SimdOctaword targets[6];  /* 0x130 */
    f32 pitch;                  /* 0x1F0 */
    u8 pad1F4[0x2A0 - 0x1F4];
} CannonEntitySettings;

/* A cannon that turns to one of up to six targets. 0xA00 bytes. */
#ifdef __cplusplus
struct CannonEntity : Entity {
#else
typedef struct CannonEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    CannonEntitySettings settings;      /* 0x60 */
    s32 frames;                         /* 0x300 */
    f32 time;                           /* 0x304 */
    u8 pad308[0x310 - 0x308];
    CannonEntityTransform transform;    /* 0x310 */
    CannonEntityTransform body;         /* 0x380: turns by yaw */
    CannonEntityTransform barrel;       /* 0x3F0: turns by pitch */
    f32 f460;
    f32 yaw, pitch;                     /* 0x464 */
    u8 pad46C[0x470 - 0x46C];
    SimdVector f470;
    void *states;                       /* 0x480: state machine, AimingState at first */
    b8 touched;                         /* 0x484 */
    b8 hasTarget[6];                    /* 0x485 */
    u8 pad48B[0x490 - 0x48B];
    CannonEntityTransform targets[6];   /* 0x490 */
    b8 hasArea[6];                      /* 0x730 */
    u8 pad736[0x740 - 0x736];
    CannonEntityTransform areas[6];     /* 0x740: the player in one of them selects the target */
    u32 target;                         /* 0x9E0: -1 for none */
    void *standModel, *bodyModel, *barrelModel; /* 0x9E4 */
    f32 barrelTime;                     /* 0x9F0: time of the animation of barrelModel */
    b8 anyTarget;                       /* 0x9F4 */
    u8 pad9F5[0xA00 - 0x9F5];
#ifdef __cplusplus

    CannonEntity();
    virtual ~CannonEntity() throw();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} CannonEntity;
#endif

#endif
