#ifndef GAME_ENTITY_CARENTITY_H
#define GAME_ENTITY_CARENTITY_H

#include "game/entity.h"

/* What query("Trigger") returns: a switch with its own table. */
struct CarEntityTrigger {
    const void *vtable;
    bool on;                        /* the state of this frame */
    s32 f08, f0C;                   /* both 9 at first */
    f32 time;
    bool next;                      /* preDraw copies it to on */
};

/* What the object is made from: the settings of new_ent("Car", ...). 0x140 bytes. */
struct CarEntitySettings {
    simd::Octaword f000;
    simd::Octaword name;            /* 0x020 */
    simd::Octaword model;           /* 0x040 */
    simd::Octaword animation;       /* 0x060, or empty */
    simd::Octaword path;            /* 0x080 */
    simd::Octaword tripBehavior;    /* 0x0A0 */
    f32 startTime;                  /* 0x0C0: "init_pos", place on the path at first */
    f32 speed;                      /* 0x0C4: "speed_ratio" */
    bool monkeyCar;                 /* 0x0C8: jumps, and func_005CCF30 moves it */
    simd::Octaword monkey;          /* 0x0D0: "ape_name", or empty */
    simd::Octaword jumpTrigger;     /* 0x0F0: "watch_jump_trigger" */
    f32 runawaySpeed;               /* 0x110: "v_runaway_ratio" */
    f32 runawayAcceleration;        /* 0x114: "a_runaway_ratio" */
    s32 hitPoints;                  /* 0x118: "hp" */
    simd::Octaword touchMeaning;    /* 0x120: what a touch does: "drag2player", "damage2player", ... */
};

/* A model with an origin and an axis. */
struct CarEntityMarker {
    simd::Vector position, axis;
    void *model;
};

/* Two points and their distance (func_003724E4). */
struct CarEntityLink {
    simd::Vector *from, *to;
    f32 length;
};

/* A corner of the surface of a car. 0xF0 bytes. */
struct CarEntityPoint {
    u8 pad00[0x20];
    CarEntityLink links[2];         /* 0x20: to its two neighbours */
    u8 pad38[8];
    simd::Vector position;          /* 0x40 */
    u8 pad50[0x80 - 0x50];
    simd::Vector direction;         /* 0x80 */
    u8 pad90[0xE4 - 0x90];
    bool fixed;                     /* 0xE4 */
};

/* A car that follows a path. 0x430 bytes. */
struct CarEntity : Entity {
    void *car;                      /* 0x058: query("Car") gives the address */
    CarEntityTrigger trigger;       /* 0x05C: on while the player touches it */
    CarEntitySettings settings;     /* 0x080 */
    void *model;                    /* 0x1C0 */
    CarEntityMarker marker;         /* 0x1D0 */
    s32 pathId;                     /* 0x200: -1 for none */
    f32 time;                       /* 0x204 */
    f32 f208;                       /* 0x208: counts up from 1000 */
    simd::Vector world[4];          /* 0x210 */
    simd::Vector drag[4];           /* 0x250: moves who stands on it; getMatrix("drag") gives it away */
    f32 dragTime;                   /* 0x290: drag follows the path only when this is above 0.2 */
    void *path;                     /* 0x294: or 0 */
    f32 animationTime;              /* 0x298 */
    void *surface;                  /* 0x29C: between the four points, or 0 */
    CarEntityPoint *points[4];      /* 0x2A0: only with settings.monkeyCar */
    f32 pathTime;                   /* 0x2B0 */
    f32 swayAngle, sway;            /* 0x2B4 */
    simd::Vector lastPosition;      /* 0x2C0 */
    f32 yaw;                        /* 0x2D0 */
    bool started;                   /* 0x2D4 */
    s32 *links, *linksEnd, *linksLimit; /* 0x2D8 */
    s32 f2E4, f2E8;
    s32 link;                       /* 0x2EC: number of the current one */
    s32 frames;                     /* 0x2F0 */
    s32 phase;                      /* 0x2F4: no particles in phase 3 */
    f32 f2F8, f2FC, f300;
    s32 f304, f308;
    f32 hitTime;                    /* 0x30C: since the last hit */
    bool hit;                       /* 0x310 */
    f32 bobTime;                    /* 0x314: for the bobbing of the model */
    f32 height, heightSpeed;        /* 0x318: it jumps when it is hit */
    f32 f320;
    bool hidden;                    /* 0x324 */
    f32 moved;                      /* 0x328: way of the last frame */
    bool jumpTriggerOn;             /* 0x32C: what func_0037AB94 gives for settings.jumpTrigger */
    simd::Vector ground;            /* 0x330: the point below it (func_005CCE74) */
    simd::Vector f340;
    bool onGround;                  /* 0x350: ground is valid */
    simd::Vector lastWorld[4];      /* 0x360: world in the last preDraw */
    s32 f3A0;
    u8 transmitter[0x80] __attribute__((aligned(16))); /* 0x3B0: query("InfTransmitter") */

    CarEntity(const CarEntitySettings &settings);
    virtual ~CarEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};

#endif
