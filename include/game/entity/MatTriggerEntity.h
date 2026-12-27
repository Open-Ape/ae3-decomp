#ifndef GAME_ENTITY_MATTRIGGERENTITY_H
#define GAME_ENTITY_MATTRIGGERENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

/* A place in the world: the three vectors and the matrix. */
typedef struct MatTriggerEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} MatTriggerEntityTransform;

/* A switch with two models that is on while something stands on it. It plays one animation when it turns on and another
 * one when it turns off. */
#ifdef __cplusplus
struct MatTriggerEntity : Entity {
#else
typedef struct MatTriggerEntity {
    ENTITY_FIELDS
#endif
#ifdef __cplusplus
    TriggerPart trigger;                /* 0x058 */
#else
    u8 trigger[0x18];
#endif
    void *model;                        /* 0x070 */
    u8 pad74[0x80 - 0x74];
    SimdOctaword animationOn;           /* 0x080 */
    SimdOctaword animationOff;          /* 0x0A0 */
    SimdVector matrix[4];               /* 0x0C0 */
    u8 pad100[0x104 - 0x100];
    f32 animationTime;                  /* 0x104 */
    b8 touched;                         /* 0x108: in this frame */
    s32 side;                           /* 0x10C: 2 while on, 1 while off */
    void *secondModel;                  /* 0x110 */
    b8 once;                            /* 0x114: stays on until the message "off" */
    s32 updates;                        /* 0x118 */
    u8 pad11C[0x120 - 0x11C];
    MatTriggerEntityTransform transform;    /* 0x120 */
    SimdOctaword ownName;               /* 0x190 */
    SimdOctaword parent;                /* 0x1B0: another object that carries it, or empty */
    SimdOctaword parentPoint;           /* 0x1D0 */
    s32 touches;                        /* 0x1F0 */
    s32 messages[2];                    /* 0x1F4: query("MessagePipe") */
    b8 vehicleOnly;                     /* 0x1FC: only a "vehicleIF" can touch it */
    u8 pad1FD[0x200 - 0x1FD];
    f32 time;                           /* 0x200: since it changed */
    b8 box;                             /* 0x204: "sensor_cube", its range is a box and not a sphere */
    u8 pad205[0x210 - 0x205];
    SimdVector boxSize;                 /* 0x210: "sensor_cube_x", "_y", "_z" */
    SimdVector movement;                /* 0x220: of this frame */
#ifdef __cplusplus

    MatTriggerEntity();
    virtual ~MatTriggerEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};
#else
} MatTriggerEntity;
#endif

#endif
