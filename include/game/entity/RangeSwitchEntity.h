#ifndef GAME_ENTITY_RANGESWITCHENTITY_H
#define GAME_ENTITY_RANGESWITCHENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

struct RangeSwitchEntity;

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct RangeSwitchEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} RangeSwitchEntityTransform;

/* What the object is made from. 0x590 bytes. */
typedef struct RangeSwitchEntitySettings {
    SimdOctaword f000;
    SimdOctaword name;            /* 0x020 */
    SimdOctaword place;           /* 0x040: name of its transform, or empty */
    SimdOctaword otherPlace;      /* 0x060: used if place is empty */
    SimdOctaword state;           /* 0x080: what kind of switch it is: "none", "kite", "dash_ball", ... */
    u8 pad0A0[0xC0 - 0xA0];
    SimdOctaword model;           /* 0x0C0, or empty */
    SimdOctaword animation;       /* 0x0E0, or empty */
    f32 animationSpeed;             /* 0x100 */
    u8 pad104[0x160 - 0x104];
    b8 unitScale;                 /* 0x160: ignores the scale of the place */
    u8 pad161[0x270 - 0x161];
    SimdOctaword visibleTrigger;  /* 0x270: the model shows only while the trigger of this object is on, or empty */
    u8 pad290[0x2D0 - 0x290];
    b8 seesaw;                    /* 0x2D0: has the state Seesaw as well */
    u8 pad2D1[0x370 - 0x2D1];
    b8 sharedModel;               /* 0x370 */
    b8 f371;
    b8 rememberA;                 /* 0x372: stays on once it was on: one table keeps its name */
    b8 rememberB;                 /* 0x373: the same with another table */
    u8 pad374[0x380 - 0x374];
    SimdOctaword animationMode;   /* 0x380: "LoopTrip", "OneWayTrip" or "ValueTrip" */
    u8 pad3A0[0x3C0 - 0x3A0];
    SimdOctaword touchMeaning;    /* 0x3C0: what a touch does: "damage2player", "onlyplayer", ... */
    u8 pad3E0[0x410 - 0x3E0];
    SimdOctaword next[4];         /* 0x410: the next ones of a dash ball */
    u8 pad490[0x493 - 0x490];
    b8 enemyOnly;                 /* 0x493: only the monkey with the name monkey can touch it */
    u8 pad494[0x4A0 - 0x494];
    SimdOctaword monkey;          /* 0x4A0 */
    SimdOctaword parent;          /* 0x4C0: another object that carries it, or empty */
    SimdOctaword parentPoint;     /* 0x4E0 */
    SimdOctaword animationSource; /* 0x500: the object whose value is the time of the animation */
    SimdOctaword shapes;          /* 0x520: name of extra shapes, or empty */
    b8 box;                       /* 0x540: enters a box of its own for touches */
    u8 pad541[0x570 - 0x541];
    SimdOctaword only;            /* 0x570: the only object that can touch it, or empty */
} RangeSwitchEntitySettings;

/* A switch that something in its range turns on; its states also make doors, spawners, seesaws and dash balls of it. */
#ifdef __cplusplus
struct RangeSwitchEntity : Entity {
#else
typedef struct RangeSwitchEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    RangeSwitchEntitySettings settings; /* 0x060 */
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x5F0 */
#else
    u8 trigger[0x18];
#endif
    f32 animationSpeed;                 /* 0x608: "sec_prohibit" */
    b8 touched;                         /* 0x60C: in this frame */
    u8 pad60D[0x610 - 0x60D];
    SimdVector boxPosition;             /* 0x610 */
    SimdVector boxRotation;             /* 0x620: quaternion */
    SimdVector boxSize;                 /* 0x630 */
    void *touchStates, *states, *extraStates;   /* 0x640: state machines */
    void *model;                        /* 0x64C, or 0 */
    f32 time;                           /* 0x650: of the animation */
    u8 pad654[0x660 - 0x654];
    RangeSwitchEntityTransform transform;   /* 0x660 */
    SimdVector local[4];                /* 0x6D0 */
    f32 animationLength;                /* 0x710 */
    u8 pad714[0x720 - 0x714];
    SimdVector change[4];               /* 0x720: how the matrix changed in this frame */
    SimdVector world[4];                /* 0x760 */
    RangeSwitchEntityTransform start;   /* 0x7A0 */
    s32 f810;
    u8 pad814[0x820 - 0x814];
    SimdVector modelMatrix[4];          /* 0x820 */
    s32 touches;                        /* 0x860 */
    s32 messages[2];                    /* 0x864: query("MessagePipe") */
    void *generator;                    /* 0x86C: query("generator"), or 0 */
    s32 motionEvents[4];                /* 0x870 */
    b8 f880;                            /* preDraw leaves the visibility of the model alone */
    s32 frames;                         /* 0x884: counts preDraw */
    u8 pad888[0x890 - 0x888];
    SimdOctaword f890;
    s32 updates;                        /* 0x8B0 */
    s32 events[2];                      /* 0x8B4: query("EvInterface") */
    void *shapes;                       /* 0x8BC: made from settings.shapes, or 0 */
    void *soundHolder;                  /* 0x8C0: query("SeEntHolder") makes it */
    void *snap;                         /* 0x8C4: holds the player for "snapplayer", or 0 */
    void *activity;                     /* 0x8C8: says if it is drawn, touched and heard */
    u8 pad8CC[0x8D0 - 0x8CC];
#ifdef __cplusplus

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
#else
} RangeSwitchEntity;
#endif

#endif
