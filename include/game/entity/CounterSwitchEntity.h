#ifndef GAME_ENTITY_COUNTERSWITCHENTITY_H
#define GAME_ENTITY_COUNTERSWITCHENTITY_H

#include "game/entity.h"

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct CounterSwitchEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} CounterSwitchEntityTransform;

/* What query("Trigger") returns: a switch with its own table, here with the counter. */
typedef struct CounterSwitchEntityTrigger {
    const void *vtable;
    b8 on;
    s32 count, limit;               /* both settings.count at first */
    s32 f10;
} CounterSwitchEntityTrigger;

/* What the object is made from: the settings of new_ent("CountSwitch", ...). 0x120 bytes. */
typedef struct CounterSwitchEntitySettings {
    SimdOctaword f000;
    SimdOctaword name;            /* 0x020 */
    SimdOctaword model;           /* 0x040 */
    SimdOctaword place;           /* 0x060: name of its transform */
    SimdOctaword f080;
    SimdOctaword animation;       /* 0x0A0 */
    s32 count;                      /* 0x0C0: "init_cnt" */
    f32 upperTime;                  /* 0x0C4: "upper_time", after this time without a hit it counts up by one */
    f32 prohibitTime;               /* 0x0C8: "prohibit_time", so long no other hit counts */
    SimdOctaword path;            /* 0x0D0, or empty */
    SimdOctaword tripBehavior;    /* 0x0F0 */
    f32 startTime;                  /* 0x110: "init_pos", place on the path at first */
} CounterSwitchEntitySettings;

/* A switch that needs several hits: each one counts down, and time counts up again. 0x340 bytes. */
#ifdef __cplusplus
struct CounterSwitchEntity : Entity {
#else
typedef struct CounterSwitchEntity {
    ENTITY_FIELDS
#endif
    CounterSwitchEntityTrigger trigger; /* 0x058 */
    void *model;                    /* 0x06C */
    u8 pad70[0x74 - 0x70];
    f32 animationTime;              /* 0x074 */
    b8 touched, hit;                /* 0x078 */
    s32 phase;                      /* 0x07C: 0 starts, 1 after a hit, 2 waits for one, 3 done */
    f32 startTime;                  /* 0x080: time in phase 0 */
    f32 pauseTime;                  /* 0x084: time in phase 1 */
    f32 prohibitTime;               /* 0x088 */
    f32 waitTime;                   /* 0x08C: time in phase 2 */
    s32 frames;                     /* 0x090 */
    u8 pad94[0xA0 - 0x94];
    CounterSwitchEntityTransform transform; /* 0x0A0 */
    CounterSwitchEntitySettings settings; /* 0x110 */
    f32 hitTime;                    /* 0x230: since the last hit */
    f32 swingTime;                  /* 0x234 */
    u8 pad238[0x240 - 0x238];
    CounterSwitchEntityTransform local; /* 0x240: below transform or path */
    void *path;                     /* 0x2B0: or 0 */
    u8 pad2B4[0x2C0 - 0x2B4];
    SimdVector drag[4];             /* 0x2C0 */
    SimdVector pathMatrix[4];       /* 0x300 */
#ifdef __cplusplus

    CounterSwitchEntity(const CounterSwitchEntitySettings &settings);
    virtual ~CounterSwitchEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};
#else
} CounterSwitchEntity;
#endif

#endif
