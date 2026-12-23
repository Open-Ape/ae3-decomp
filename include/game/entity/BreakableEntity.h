#ifndef GAME_ENTITY_BREAKABLEENTITY_H
#define GAME_ENTITY_BREAKABLEENTITY_H

#include "game/entity.h"

/* What query("Trigger") returns: a switch with its own table. */
struct BreakableEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 time;
    bool next;              /* preDraw copies it to on */
};

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct BreakableEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* The last hits, to count each blow once (func_0044BE58). */
struct BreakableEntityHits {
    Hit entries[8];
    s32 next;
};

/* A tremble of the model after a hit (func_002464B0 starts it, func_002464D0 moves it on). */
struct BreakableEntityShake {
    const void *vtable;
    u8 pad04[0xC];
    simd::Vector offset;
    s32 active;
    s32 f24;
    f32 f28, f2C;
    s32 f30, f34;
};

/* A deque of pointers (func_005BF9AC). */
struct BreakableEntityDeque {
    s32 map, size;
    s32 start[4], finish[4];
};

/* What the object is made from. 0x360 bytes. */
struct BreakableEntitySettings {
    simd::Octaword f000;
    simd::Octaword name;            /* 0x020 */
    simd::Octaword model;           /* 0x040 */
    simd::Octaword place;           /* 0x060: name of its transform */
    simd::Octaword animation;       /* 0x080: while it is whole */
    simd::Octaword brokenAnimation; /* 0x0A0 */
    u8 pad0C0[0x1A0 - 0xC0];
    simd::Octaword part;            /* 0x1A0: "none" or "rotpanel" */
    u8 pad1C0[0x220 - 0x1C0];
    simd::Octaword target;          /* 0x220: name of the transform of targetMatrix */
    f32 f240;
    f32 shake;                      /* 0x244: it trembles when hit if this is not negative */
    bool f248, f249;                /* ask a registry for the name; the answer goes to f24A */
    bool f24A;
    s32 life;                       /* 0x24C */
    f32 swing;                      /* 0x250: width of the swing after a hit */
    u8 pad254[0x280 - 0x254];
    simd::Octaword parent;          /* 0x280: another object that carries it */
    simd::Octaword parentPoint;     /* 0x2A0 */
    bool vehicleOnly;               /* 0x2C0: only two named objects can break it, one is "vehicle" */
    u8 pad2C1[0x2F0 - 0x2C1];
    simd::Octaword event;           /* 0x2F0 */
    f32 points;                     /* 0x310: printed next to the power of a hit */
    u8 pad314[0x320 - 0x314];
    simd::Octaword section;         /* 0x320: section of the configuration, or empty */
    u8 pad340[0x360 - 0x340];
};

/* An object of the stage that breaks when it is hit. 0xA80 bytes. */
struct BreakableEntity : Entity {
    u8 pad58[0x60 - 0x58];
    simd::Octaword animation;           /* 0x60: the one that runs */
    f32 animationTime;                  /* 0x80 */
    BreakableEntityTrigger trigger;     /* 0x84 */
    u8 transmitter[0x80] __attribute__((aligned(16))); /* 0xA0: query("InfTransmitter") */
    BreakableEntitySettings settings;   /* 0x120 */
    bool touched;                       /* 0x480 */
    bool damaged;                       /* 0x481: by a hit or by the message "kick" */
    bool touchedByCar;                  /* 0x482: by the player as "rccar" */
    simd::Vector homePosition, homeRotation, homeScale; /* 0x490 */
    s32 **states;                       /* 0x4C0: state machine, VLocalIdleState at first */
    BreakableEntityTransform transform; /* 0x4D0 */
    void *model;                        /* 0x540 */
    BreakableEntityTransform local;     /* 0x550: below transform */
    s32 **partStates;                   /* 0x5C0: state machine of settings.part */
    bool blinks;                        /* 0x5C4 */
    simd::Vector base[4];               /* 0x5D0: matrix, applied to the model first */
    f32 time;                           /* 0x610 */
    simd::Vector targetMatrix[4];       /* 0x620: goes to transmitter */
    u8 pad660[0x680 - 0x660];
    bool hidden;                        /* 0x680 */
    s32 messages[2];                    /* 0x684: query("MessagePipe") */
    s32 life;                           /* 0x68C */
    f32 blinkTime;                      /* 0x690 */
    bool inView;                        /* 0x694 */
    f32 viewRadius;                     /* 0x698: 100 */
    simd::Octaword *particles, *particlesEnd, *particlesLimit; /* 0x69C: names from the message "set_particle" */
    bool started;                       /* 0x6A8 */
    s32 f6AC;
    void *region;                       /* 0x6B0: finds the entry for position */
    s32 regionState;                    /* 0x6B4: what region found; 2 is nothing */
    simd::Vector world[4];              /* 0x6C0: matrix */
    void *reactions;                    /* 0x700: reactions of "breakable" to the kinds of hits */
    void *soundHolder;                  /* 0x704: query("SeEntHolder") */
    BreakableEntityDeque damages;       /* 0x708: hits to work on */
    BreakableEntityHits hits;           /* 0x730 */
    f32 swingTime;                      /* 0x9C0 */
    simd::Vector swing;                 /* 0x9D0 */
    void *event;                        /* 0x9E0: from settings.event */
    void *eventListener;                /* 0x9E4 */
    s32 f9E8;                           /* query("BreakableIfc") returns its address */
    void *visibility;                   /* 0x9EC: flags that messages switch (func_00381ACC) */
    simd::Vector lastWorld[4];          /* 0x9F0 */
    BreakableEntityShake shake;         /* 0xA30 */
    bool hitByOther;                    /* 0xA70: not by the player */
    s32 fA74;
    bool alwaysActive;                  /* 0xA78: "force_always" of the configuration */
    bool regionOnly;                    /* 0xA79: "see_active_reg" */
    f32 sensorLength;                   /* 0xA7C: "len_add_sensor" */

    BreakableEntity();
    virtual ~BreakableEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};

#endif
