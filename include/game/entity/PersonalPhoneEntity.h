#ifndef GAME_ENTITY_PERSONALPHONEENTITY_H
#define GAME_ENTITY_PERSONALPHONEENTITY_H

#include "game/entity.h"

/* What the object is made from. */
typedef struct PersonalPhoneEntitySettings {
    SimdOctaword name;
    SimdOctaword place;           /* 0x020: name of its transform */
    SimdOctaword f040;
    SimdOctaword kind;            /* 0x060: "receiver" or "transmitter" */
} PersonalPhoneEntitySettings;

/* A place in the world: the three vectors and the matrix. */
typedef struct PersonalPhoneEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} PersonalPhoneEntityTransform;

#ifdef __cplusplus
/* The last hits, to count each blow once (boss_HitHistory_isNew). */
struct PersonalPhoneEntityHits {
    Hit entries[8];
    s32 next;
};
#endif

/* A phone that something can hit; the hit gives it speed and an axis to turn around. */
#ifdef __cplusplus
struct PersonalPhoneEntity : Entity {
#else
typedef struct PersonalPhoneEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    PersonalPhoneEntitySettings settings;   /* 0x060 */
    void **modelsBegin, **modelsEnd, **modelsLimit; /* 0x0E0: vector of the models */
    void *model;                        /* 0x0EC */
    PersonalPhoneEntityTransform transform; /* 0x0F0 */
    s32 f160, f164;
    b8 hit;                             /* 0x168 */
    u8 pad169[0x170 - 0x169];
#ifdef __cplusplus
    PersonalPhoneEntityHits hits;       /* 0x170 */
#else
    u8 hits[0x290];
#endif
    const void *f400;                   /* table of another part */
    u8 pad404[0x410 - 0x404];
    SimdVector f410[8];
    void *f490;                         /* update calls it */
    u8 pad494[0x4A0 - 0x494];
    SimdVector hitPoint;                /* 0x4A0 */
    SimdVector hitAxis;                 /* 0x4B0 */
    f32 f4C0, f4C4;
    u8 pad4C8[0x4D0 - 0x4C8];
    SimdVector push;                    /* 0x4D0: direction of the last hit */
    s32 f4E0;
    f32 speed;                          /* 0x4E4: grows with each hit */
    s32 f4E8, f4EC;
    f32 f4F0;                           /* counts up */
    f32 hitPower;                       /* 0x4F4 */
    s32 f4F8, f4FC;
    SimdVector f500;
    b8 f510;                            /* set at first if a table has the name of this transmitter */
    b8 f511;
    s32 f514, f518;
    f32 hitTime;                        /* 0x51C: counts up; hits do nothing below 0.3 */
    f32 f520;                           /* counts up */
    f32 f524;
    b8 inView;                          /* 0x528: what SceneCamera_isVisible says for its place and the distance 3000 */
    s32 f52C, f530;
    s32 updates;                        /* 0x534 */
    u8 pad538[0x540 - 0x538];
    SimdVector home;                    /* 0x540: where it was at first */
#ifdef __cplusplus

    PersonalPhoneEntity();
    virtual ~PersonalPhoneEntity() throw();
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void update();
};
#else
} PersonalPhoneEntity;
#endif

#endif
