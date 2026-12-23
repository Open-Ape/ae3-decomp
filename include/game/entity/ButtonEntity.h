#ifndef GAME_ENTITY_BUTTONENTITY_H
#define GAME_ENTITY_BUTTONENTITY_H

#include "game/entity.h"

/* What query("Trigger") returns: a switch with its own table. */
struct ButtonEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 time;
    bool next;              /* preDraw copies it to on */
};

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct ButtonEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* The last hits, to count each blow once (func_0044BE58). */
struct ButtonEntityHits {
    Hit entries[8];
    s32 next;
};

/* What the object is made from. 0x1F0 bytes. */
struct ButtonEntitySettings {
    simd::Octaword f000;
    simd::Octaword name;            /* 0x020 */
    simd::Octaword model;           /* 0x040 */
    simd::Octaword place;           /* 0x060: name of its transform */
    simd::Octaword animationOn;     /* 0x080 */
    simd::Octaword animationOff;    /* 0x0A0 */
    bool on;                        /* 0x0C0: at first */
    u8 pad0C1[0xC8 - 0xC1];
    bool once;                      /* 0x0C8: "bOnceChange", hits do nothing while on is set */
    simd::Octaword secondModel;     /* 0x0D0, or empty */
    simd::Octaword from, to;        /* 0x0F0: the transforms it moves between, or empty */
    f32 f130;
    s32 f134, f138;
    u8 pad13C[0x160 - 0x13C];
    bool lever;                     /* 0x160: the kind with three models that can be hit from every side */
    u8 pad161[0x170 - 0x161];
    simd::Octaword parent;          /* 0x170: another object that carries it, or empty */
    simd::Octaword parentPoint;     /* 0x190 */
    u8 pad1B0[0x1E0 - 0x1B0];
    bool playerOnly;                /* 0x1E0 */
    bool namedOnly;                 /* 0x1E1: only two named objects can hit it */
    u8 pad1E2[0x1F0 - 0x1E2];
};

/* A switch of the stage: a hit turns it on and off. 0x730 bytes. */
struct ButtonEntity : Entity {
    u8 pad58[0x60 - 0x58];
    ButtonEntitySettings settings;      /* 0x60 */
    ButtonEntityTrigger trigger;        /* 0x250 */
    ButtonEntity *owner;                /* 0x268: itself */
    void *model;                        /* 0x26C */
    simd::Octaword animationOn;         /* 0x270 */
    simd::Octaword animationOff;        /* 0x290 */
    s32 f2B0;
    f32 animationTime;                  /* 0x2B4 */
    bool touched;                       /* 0x2B8 */
    bool hit;                           /* 0x2B9 */
    s32 f2BC;
    f32 f2C0;
    s32 f2C4;
    ButtonEntityTransform transform;    /* 0x2D0 */
    ButtonEntityTransform local;        /* 0x340: below transform */
    f32 f3B0, f3B4, f3B8;               /* 0x3B0, 0x3B4: count up */
    void *secondModel, *thirdModel;     /* 0x3BC, or 0 */
    void *motion;                       /* 0x3C4: moves it between settings.from and settings.to, or 0 */
    simd::Vector motionMatrix[4];       /* 0x3D0 */
    simd::Vector motionBase[4];         /* 0x410 */
    bool f450;                          /* the models are hidden while it is set */
    f32 hitTime;                        /* 0x454: since the last hit */
    bool pending;                       /* 0x458 */
    bool enabled;                       /* 0x459 */
    s32 messages[2];                    /* 0x45C: query("MessagePipe") */
    f32 barTime;                        /* 0x464: "sec_toggle_bar" */
    f32 switchTime;                     /* 0x468: "sec_toggle_switch" */
    bool f46C;
    s32 events[2];                      /* 0x470: query("EvInterface") */
    bool hidden;                        /* 0x478: message "deactive" */
    void *soundHolder;                  /* 0x47C: query("SeEntHolder") */
    bool side;                          /* 0x480: changes with each hit */
    s32 f484;
    f32 f488;
    bool blocked;                       /* 0x48C: hits have no effect */
    ButtonEntityHits hits;              /* 0x490 */
    s32 frames;                         /* 0x720 */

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

#endif
