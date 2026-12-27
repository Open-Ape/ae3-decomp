#ifndef GAME_ENTITY_BULLETENTITY_WEAPON_H
#define GAME_ENTITY_BULLETENTITY_WEAPON_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* One record of the table "w_bullet.exdb": both bullet classes read it. */
typedef struct BulletParams {
    u8 pad00[0x20];
    SimdOctaword motion;      /* 0x20: motion of the model, or empty */
    u128 hitKind;               /* 0x40 */
    u8 pad50[0x10];
    SimdOctaword hitEffect;   /* 0x60 */
    SimdOctaword startEffect; /* 0x80 */
    SimdOctaword wallEffect;  /* 0xA0 */
    SimdOctaword endEffect;   /* 0xC0: when its time is over */
    SimdOctaword trailEffect; /* 0xE0 */
    SimdOctaword model;       /* 0x100: or empty */
    SimdOctaword hitSound;    /* 0x120 */
    SimdOctaword startSound;  /* 0x140 */
    SimdOctaword wallSound;   /* 0x160 */
    u8 pad180[0x20];
    f32 wallRadius;             /* 0x1A0 */
    f32 power;                  /* 0x1A4 */
    f32 lifetime;               /* 0x1A8 */
    f32 scale;                  /* 0x1AC */
    f32 hitRadius;              /* 0x1B0 */
    f32 range;                  /* 0x1B4: for shadow_addBelow */
    f32 speed;                  /* 0x1B8 */
    f32 angleSpeed;             /* 0x1BC */
    s32 goesOn;                 /* 0x1C0: a hit does not end it */
    u8 pad1C4[0xC];
} BulletParams;  /* 0x1D0 */

/* A bullet that flies straight on until it hits an object or a wall or its time is over. */
#ifdef __cplusplus
struct BulletEntity_Weapon : Entity {
#else
typedef struct BulletEntity_Weapon {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SimdVector location, previous;      /* 0x60, 0x70: now and in the last frame */
    SimdVector direction;               /* 0x80 */
    SimdVector velocity;                /* 0x90 */
    SimdVector orientation;             /* 0xA0: quaternion */
    f32 motionTime;                     /* 0xB0 */
    f32 timeLeft;                       /* 0xB4 */
    f32 angle;                          /* 0xB8: around its direction */
    BulletParams *params;               /* 0xBC */
    BulletParams *ownParams;            /* 0xC0: a copy that others may change, made by the first query */
#ifdef __cplusplus
    WeaponPart link;                    /* 0xC4 */
#else
    u8 link[0x14];
#endif
    b8 hitWall;                         /* 0xD8 */
    u8 padD9[0xE0 - 0xD9];
    SimdVector wallNormal;              /* 0xE0 */
    s32 hitTest;                        /* 0xF0: 0 sphere, 1 line, 2 capsule from the last place to this one */
    Entity *source;                     /* 0xF4: who fired it; it does not hit him */
    s64 serial;                         /* 0xF8 */
    b8 active;                          /* 0x100: it can hit */
    b8 f101;
    void *model;                        /* 0x104 */
    u16 trail[2];                       /* 0x108: handle of the trail effect */
#ifdef __cplusplus

    BulletEntity_Weapon();
    virtual ~BulletEntity_Weapon() throw();
    virtual void *query(u128 part);
    virtual void onKill();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} BulletEntity_Weapon;
#endif
 /* 0x110 */

#endif
