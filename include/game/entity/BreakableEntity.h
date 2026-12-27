#ifndef GAME_ENTITY_BREAKABLEENTITY_H
#define GAME_ENTITY_BREAKABLEENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct BreakableEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} BreakableEntityTransform;

#ifdef __cplusplus
/* The last hits, to count each blow once (boss_HitHistory_isNew). */
struct BreakableEntityHits {
    Hit entries[8];
    s32 next;
};
#endif

/* A tremble of the model after a hit (boss_ColorFlash_start starts it, boss_ColorFlash_update moves it on). */
typedef struct BreakableEntityShake {
    const void *vtable;
    u8 pad04[0xC];
    SimdVector offset;
    s32 active;
    s32 f24;
    f32 f28, f2C;
    s32 f30, f34;
} BreakableEntityShake;

/* A deque of pointers (deque_initializeMap_DamageRecord). */
typedef struct BreakableEntityDeque {
    s32 map, size;
    s32 start[4], finish[4];
} BreakableEntityDeque;

/* What the object is made from. 0x360 bytes. */
typedef struct BreakableEntitySettings {
    SimdOctaword f000;
    SimdOctaword name;            /* 0x020 */
    SimdOctaword model;           /* 0x040 */
    SimdOctaword place;           /* 0x060: name of its transform */
    SimdOctaword animation;       /* 0x080: while it is whole */
    SimdOctaword brokenAnimation; /* 0x0A0 */
    u8 pad0C0[0x1A0 - 0xC0];
    SimdOctaword part;            /* 0x1A0: "none" or "rotpanel" */
    u8 pad1C0[0x220 - 0x1C0];
    SimdOctaword target;          /* 0x220: name of the transform of targetMatrix */
    f32 f240;
    f32 shake;                      /* 0x244: it trembles when hit if this is not negative */
    b8 f248, f249;                /* ask a registry for the name; the answer goes to f24A */
    b8 f24A;
    s32 life;                       /* 0x24C */
    f32 swing;                      /* 0x250: width of the swing after a hit */
    u8 pad254[0x280 - 0x254];
    SimdOctaword parent;          /* 0x280: another object that carries it */
    SimdOctaword parentPoint;     /* 0x2A0 */
    b8 vehicleOnly;               /* 0x2C0: only two named objects can break it, one is "vehicle" */
    u8 pad2C1[0x2F0 - 0x2C1];
    SimdOctaword event;           /* 0x2F0 */
    f32 points;                     /* 0x310: printed next to the power of a hit */
    u8 pad314[0x320 - 0x314];
    SimdOctaword section;         /* 0x320: section of the configuration, or empty */
    u8 pad340[0x360 - 0x340];
} BreakableEntitySettings;

/* An object of the stage that breaks when it is hit. 0xA80 bytes. */
#ifdef __cplusplus
struct BreakableEntity : Entity {
#else
typedef struct BreakableEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SimdOctaword animation;             /* 0x60: the one that runs */
    f32 animationTime;                  /* 0x80 */
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x84 */
#else
    u8 trigger[0x18];
#endif
    u8 pad9C[0xA0 - 0x9C];
    u8 transmitter[0x80] __attribute__((aligned(16))); /* 0xA0: query("InfTransmitter") */
    BreakableEntitySettings settings;   /* 0x120 */
    b8 touched;                         /* 0x480 */
    b8 damaged;                         /* 0x481: by a hit or by the message "kick" */
    b8 touchedByCar;                    /* 0x482: by the player as "rccar" */
    u8 pad483[0x490 - 0x483];
    SimdVector homePosition, homeRotation, homeScale;   /* 0x490 */
    s32 **states;                       /* 0x4C0: state machine, VLocalIdleState at first */
    u8 pad4C4[0x4D0 - 0x4C4];
    BreakableEntityTransform transform; /* 0x4D0 */
    void *model;                        /* 0x540 */
    u8 pad544[0x550 - 0x544];
    BreakableEntityTransform local;     /* 0x550: below transform */
    s32 **partStates;                   /* 0x5C0: state machine of settings.part */
    b8 blinks;                          /* 0x5C4 */
    u8 pad5C5[0x5D0 - 0x5C5];
    SimdVector base[4];                 /* 0x5D0: matrix, applied to the model first */
    f32 time;                           /* 0x610 */
    u8 pad614[0x620 - 0x614];
    SimdVector targetMatrix[4];         /* 0x620: goes to transmitter */
    u8 pad660[0x680 - 0x660];
    b8 hidden;                          /* 0x680 */
    s32 messages[2];                    /* 0x684: query("MessagePipe") */
    s32 life;                           /* 0x68C */
    f32 blinkTime;                      /* 0x690 */
    b8 inView;                          /* 0x694 */
    f32 viewRadius;                     /* 0x698: 100 */
    SimdOctaword *particles, *particlesEnd, *particlesLimit;   /* 0x69C: names from the message "set_particle" */
    b8 started;                         /* 0x6A8 */
    s32 f6AC;
    void *region;                       /* 0x6B0: finds the entry for position */
    s32 regionState;                    /* 0x6B4: what region found; 2 is nothing */
    u8 pad6B8[0x6C0 - 0x6B8];
    SimdVector world[4];                /* 0x6C0: matrix */
    void *reactions;                    /* 0x700: reactions of "breakable" to the kinds of hits */
    void *soundHolder;                  /* 0x704: query("SeEntHolder") */
    BreakableEntityDeque damages;       /* 0x708: hits to work on */
#ifdef __cplusplus
    BreakableEntityHits hits;           /* 0x730 */
#else
    u8 hits[0x290];
#endif
    f32 swingTime;                      /* 0x9C0 */
    u8 pad9C4[0x9D0 - 0x9C4];
    SimdVector swing;                   /* 0x9D0 */
    void *event;                        /* 0x9E0: from settings.event */
    void *eventListener;                /* 0x9E4 */
    s32 f9E8;                           /* query("BreakableIfc") returns its address */
    void *visibility;                   /* 0x9EC: flags that messages switch (EntitySwitches_takeMessages) */
    SimdVector lastWorld[4];            /* 0x9F0 */
    BreakableEntityShake shake;         /* 0xA30 */
    b8 hitByOther;                      /* 0xA70: not by the player */
    s32 fA74;
    b8 alwaysActive;                    /* 0xA78: "force_always" of the configuration */
    b8 regionOnly;                      /* 0xA79: "see_active_reg" */
    f32 sensorLength;                   /* 0xA7C: "len_add_sensor" */
#ifdef __cplusplus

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
#else
} BreakableEntity;
#endif

#endif
