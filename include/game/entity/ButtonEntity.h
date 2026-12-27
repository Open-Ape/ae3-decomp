#ifndef GAME_ENTITY_BUTTONENTITY_H
#define GAME_ENTITY_BUTTONENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct ButtonEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} ButtonEntityTransform;

#ifdef __cplusplus
/* The last hits, to count each blow once (boss_HitHistory_isNew). */
struct ButtonEntityHits {
    Hit entries[8];
    s32 next;
};
#endif

/* What the object is made from. 0x1F0 bytes. */
typedef struct ButtonEntitySettings {
    SimdOctaword f000;
    SimdOctaword name;            /* 0x020 */
    SimdOctaword model;           /* 0x040 */
    SimdOctaword place;           /* 0x060: name of its transform */
    SimdOctaword animationOn;     /* 0x080 */
    SimdOctaword animationOff;    /* 0x0A0 */
    b8 on;                        /* 0x0C0: at first */
    u8 pad0C1[0xC8 - 0xC1];
    b8 once;                      /* 0x0C8: "bOnceChange", hits do nothing while on is set */
    SimdOctaword secondModel;     /* 0x0D0, or empty */
    SimdOctaword from, to;        /* 0x0F0: the transforms it moves between, or empty */
    f32 f130;
    s32 f134, f138;
    u8 pad13C[0x160 - 0x13C];
    b8 lever;                     /* 0x160: the kind with three models that can be hit from every side */
    u8 pad161[0x170 - 0x161];
    SimdOctaword parent;          /* 0x170: another object that carries it, or empty */
    SimdOctaword parentPoint;     /* 0x190 */
    u8 pad1B0[0x1E0 - 0x1B0];
    b8 playerOnly;                /* 0x1E0 */
    b8 namedOnly;                 /* 0x1E1: only two named objects can hit it */
    u8 pad1E2[0x1F0 - 0x1E2];
} ButtonEntitySettings;

/* A switch of the stage: a hit turns it on and off. 0x730 bytes. */
#ifdef __cplusplus
struct ButtonEntity : Entity {
#else
typedef struct ButtonEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    ButtonEntitySettings settings;      /* 0x60 */
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x250 */
#else
    u8 trigger[0x18];
#endif
    struct ButtonEntity *owner;                /* 0x268: itself */
    void *model;                        /* 0x26C */
    SimdOctaword animationOn;           /* 0x270 */
    SimdOctaword animationOff;          /* 0x290 */
    s32 f2B0;
    f32 animationTime;                  /* 0x2B4 */
    b8 touched;                         /* 0x2B8 */
    b8 hit;                             /* 0x2B9 */
    s32 f2BC;
    f32 f2C0;
    s32 f2C4;
    u8 pad2C8[0x2D0 - 0x2C8];
    ButtonEntityTransform transform;    /* 0x2D0 */
    ButtonEntityTransform local;        /* 0x340: below transform */
    f32 f3B0, f3B4, f3B8;               /* 0x3B0, 0x3B4: count up */
    void *secondModel, *thirdModel;     /* 0x3BC, or 0 */
    void *motion;                       /* 0x3C4: moves it between settings.from and settings.to, or 0 */
    u8 pad3C8[0x3D0 - 0x3C8];
    SimdVector motionMatrix[4];         /* 0x3D0 */
    SimdVector motionBase[4];           /* 0x410 */
    b8 f450;                            /* the models are hidden while it is set */
    f32 hitTime;                        /* 0x454: since the last hit */
    b8 pending;                         /* 0x458 */
    b8 enabled;                         /* 0x459 */
    s32 messages[2];                    /* 0x45C: query("MessagePipe") */
    f32 barTime;                        /* 0x464: "sec_toggle_bar" */
    f32 switchTime;                     /* 0x468: "sec_toggle_switch" */
    b8 f46C;
    u8 pad46D[0x470 - 0x46D];
    s32 events[2];                      /* 0x470: query("EvInterface") */
    b8 hidden;                          /* 0x478: message "deactive" */
    void *soundHolder;                  /* 0x47C: query("SeEntHolder") */
    b8 side;                            /* 0x480: changes with each hit */
    s32 f484;
    f32 f488;
    b8 blocked;                         /* 0x48C: hits have no effect */
    u8 pad48D[0x490 - 0x48D];
#ifdef __cplusplus
    ButtonEntityHits hits;              /* 0x490 */
#else
    u8 hits[0x290];
#endif
    s32 frames;                         /* 0x720 */
    u8 pad724[0x730 - 0x724];
#ifdef __cplusplus

    ButtonEntity();
    virtual ~ButtonEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};
#else
} ButtonEntity;
#endif

#endif
