#ifndef GAME_ENTITY_COUNTERSWITCHENTITY_H
#define GAME_ENTITY_COUNTERSWITCHENTITY_H

#include "game/entity.h"

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct CounterSwitchEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What query("Trigger") returns: a switch with its own table, here with the counter. */
struct CounterSwitchEntityTrigger {
    const void *vtable;
    bool on;
    s32 count, limit;               /* both settings.count at first */
    s32 f10;
};

/* What the object is made from: the settings of new_ent("CountSwitch", ...). 0x120 bytes. */
struct CounterSwitchEntitySettings {
    simd::Octaword f000;
    simd::Octaword name;            /* 0x020 */
    simd::Octaword model;           /* 0x040 */
    simd::Octaword place;           /* 0x060: name of its transform */
    simd::Octaword f080;
    simd::Octaword animation;       /* 0x0A0 */
    s32 count;                      /* 0x0C0: "init_cnt" */
    f32 upperTime;                  /* 0x0C4: "upper_time", after this time without a hit it counts up by one */
    f32 prohibitTime;               /* 0x0C8: "prohibit_time", so long no other hit counts */
    simd::Octaword path;            /* 0x0D0, or empty */
    simd::Octaword tripBehavior;    /* 0x0F0 */
    f32 startTime;                  /* 0x110: "init_pos", place on the path at first */
};

/* A switch that needs several hits: each one counts down, and time counts up again. 0x340 bytes. */
struct CounterSwitchEntity : Entity {
    CounterSwitchEntityTrigger trigger; /* 0x058 */
    void *model;                    /* 0x06C */
    u8 pad70[4];
    f32 animationTime;              /* 0x074 */
    bool touched, hit;              /* 0x078 */
    s32 phase;                      /* 0x07C: 0 starts, 1 after a hit, 2 waits for one, 3 done */
    f32 startTime;                  /* 0x080: time in phase 0 */
    f32 pauseTime;                  /* 0x084: time in phase 1 */
    f32 prohibitTime;               /* 0x088 */
    f32 waitTime;                   /* 0x08C: time in phase 2 */
    s32 frames;                     /* 0x090 */
    CounterSwitchEntityTransform transform; /* 0x0A0 */
    CounterSwitchEntitySettings settings; /* 0x110 */
    f32 hitTime;                    /* 0x230: since the last hit */
    f32 swingTime;                  /* 0x234 */
    CounterSwitchEntityTransform local; /* 0x240: below transform or path */
    void *path;                     /* 0x2B0: or 0 */
    simd::Vector drag[4];           /* 0x2C0 */
    simd::Vector pathMatrix[4];     /* 0x300 */

    CounterSwitchEntity(const CounterSwitchEntitySettings &settings);
    virtual ~CounterSwitchEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};

#endif
