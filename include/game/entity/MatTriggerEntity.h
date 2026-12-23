#ifndef GAME_ENTITY_MATTRIGGERENTITY_H
#define GAME_ENTITY_MATTRIGGERENTITY_H

#include "game/entity.h"

/* What query("Trigger") returns: a switch with its own table. */
struct MatTriggerEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 time;
    bool next;              /* preDraw copies it to on */
};

/* A place in the world: the three vectors and the matrix. */
struct MatTriggerEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* A switch with two models that is on while something stands on it. It plays one animation when it turns on and another
 * one when it turns off. */
struct MatTriggerEntity : Entity {
    MatTriggerEntityTrigger trigger;    /* 0x058 */
    void *model;                        /* 0x070 */
    simd::Octaword animationOn;         /* 0x080 */
    simd::Octaword animationOff;        /* 0x0A0 */
    simd::Vector matrix[4];             /* 0x0C0 */
    u8 pad100[0x104 - 0x100];
    f32 animationTime;                  /* 0x104 */
    bool touched;                       /* 0x108: in this frame */
    s32 side;                           /* 0x10C: 2 while on, 1 while off */
    void *secondModel;                  /* 0x110 */
    bool once;                          /* 0x114: stays on until the message "off" */
    s32 updates;                        /* 0x118 */
    MatTriggerEntityTransform transform;    /* 0x120 */
    simd::Octaword ownName;             /* 0x190 */
    simd::Octaword parent;              /* 0x1B0: another object that carries it, or empty */
    simd::Octaword parentPoint;         /* 0x1D0 */
    s32 touches;                        /* 0x1F0 */
    s32 messages[2];                    /* 0x1F4: query("MessagePipe") */
    bool vehicleOnly;                   /* 0x1FC: only a "vehicleIF" can touch it */
    f32 time;                           /* 0x200: since it changed */
    bool box;                           /* 0x204: "sensor_cube", its range is a box and not a sphere */
    simd::Vector boxSize;               /* 0x210: "sensor_cube_x", "_y", "_z" */
    simd::Vector movement;              /* 0x220: of this frame */

    MatTriggerEntity();
    virtual ~MatTriggerEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};

#endif
