#ifndef GAME_ENTITY_RANGESWITCHENTITY_H
#define GAME_ENTITY_RANGESWITCHENTITY_H

#include "game/entity.h"

struct RangeSwitchEntity;

/* What query("Trigger") returns: a switch with its own table. */
struct RangeSwitchEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 time;
    bool next;              /* preDraw copies it to on */
    bool always;            /* 0x15: then on is always set */
};

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct RangeSwitchEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from. 0x590 bytes. */
struct RangeSwitchEntitySettings {
    simd::Octaword f000;
    simd::Octaword name;            /* 0x020 */
    simd::Octaword place;           /* 0x040: name of its transform, or empty */
    simd::Octaword otherPlace;      /* 0x060: used if place is empty */
    simd::Octaword state;           /* 0x080: what kind of switch it is: "none", "kite", "dash_ball", ... */
    u8 pad0A0[0xC0 - 0xA0];
    simd::Octaword model;           /* 0x0C0, or empty */
    simd::Octaword animation;       /* 0x0E0, or empty */
    f32 animationSpeed;             /* 0x100 */
    u8 pad104[0x160 - 0x104];
    bool unitScale;                 /* 0x160: ignores the scale of the place */
    u8 pad161[0x270 - 0x161];
    simd::Octaword visibleTrigger;  /* 0x270: the model shows only while the trigger of this object is on, or empty */
    u8 pad290[0x2D0 - 0x290];
    bool seesaw;                    /* 0x2D0: has the state Seesaw as well */
    u8 pad2D1[0x370 - 0x2D1];
    bool sharedModel;               /* 0x370 */
    bool f371;
    bool rememberA;                 /* 0x372: stays on once it was on: one table keeps its name */
    bool rememberB;                 /* 0x373: the same with another table */
    u8 pad374[0x380 - 0x374];
    simd::Octaword animationMode;   /* 0x380: "LoopTrip", "OneWayTrip" or "ValueTrip" */
    u8 pad3A0[0x3C0 - 0x3A0];
    simd::Octaword touchMeaning;    /* 0x3C0: what a touch does: "damage2player", "onlyplayer", ... */
    u8 pad3E0[0x410 - 0x3E0];
    simd::Octaword next[4];         /* 0x410: the next ones of a dash ball */
    u8 pad490[0x493 - 0x490];
    bool enemyOnly;                 /* 0x493: only the monkey with the name monkey can touch it */
    u8 pad494[0x4A0 - 0x494];
    simd::Octaword monkey;          /* 0x4A0 */
    simd::Octaword parent;          /* 0x4C0: another object that carries it, or empty */
    simd::Octaword parentPoint;     /* 0x4E0 */
    simd::Octaword animationSource; /* 0x500: the object whose value is the time of the animation */
    simd::Octaword shapes;          /* 0x520: name of extra shapes, or empty */
    bool box;                       /* 0x540: enters a box of its own for touches */
    u8 pad541[0x570 - 0x541];
    simd::Octaword only;            /* 0x570: the only object that can touch it, or empty */
};

/* A switch that something in its range turns on; its states also make doors, spawners, seesaws and dash balls of it. */
struct RangeSwitchEntity : Entity {
    u8 pad58[0x60 - 0x58];
    RangeSwitchEntitySettings settings; /* 0x060 */
    RangeSwitchEntityTrigger trigger;   /* 0x5F0 */
    f32 animationSpeed;                 /* 0x608: "sec_prohibit" */
    bool touched;                       /* 0x60C: in this frame */
    simd::Vector boxPosition;           /* 0x610 */
    simd::Vector boxRotation;           /* 0x620: quaternion */
    simd::Vector boxSize;               /* 0x630 */
    void *touchStates, *states, *extraStates;   /* 0x640: state machines */
    void *model;                        /* 0x64C, or 0 */
    f32 time;                           /* 0x650: of the animation */
    RangeSwitchEntityTransform transform;   /* 0x660 */
    simd::Vector local[4];              /* 0x6D0 */
    f32 animationLength;                /* 0x710 */
    simd::Vector change[4];             /* 0x720: how the matrix changed in this frame */
    simd::Vector world[4];              /* 0x760 */
    RangeSwitchEntityTransform start;   /* 0x7A0 */
    s32 f810;
    simd::Vector modelMatrix[4];        /* 0x820 */
    s32 touches;                        /* 0x860 */
    s32 messages[2];                    /* 0x864: query("MessagePipe") */
    void *generator;                    /* 0x86C: query("generator"), or 0 */
    s32 motionEvents[4];                /* 0x870 */
    bool f880;                          /* preDraw leaves the visibility of the model alone */
    s32 frames;                         /* 0x884: counts preDraw */
    simd::Octaword f890;
    s32 updates;                        /* 0x8B0 */
    s32 events[2];                      /* 0x8B4: query("EvInterface") */
    void *shapes;                       /* 0x8BC: made from settings.shapes, or 0 */
    void *soundHolder;                  /* 0x8C0: query("SeEntHolder") makes it */
    void *snap;                         /* 0x8C4: holds the player for "snapplayer", or 0 */
    void *activity;                     /* 0x8C8: says if it is drawn, touched and heard */

    RangeSwitchEntity();
    virtual ~RangeSwitchEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};

#endif
