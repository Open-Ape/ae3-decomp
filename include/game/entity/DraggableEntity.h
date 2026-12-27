#ifndef GAME_ENTITY_DRAGGABLEENTITY_H
#define GAME_ENTITY_DRAGGABLEENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

struct EntityStateMachine;

/* A place in the world; EntityTransform_makeMatrix makes the matrix from the three vectors. */
typedef struct DraggableEntityTransform {
    SimdVector position, rotation, scale;
    SimdVector matrix[4];
} DraggableEntityTransform;

/* What the object is made from: the settings of new_ent("Draggable", ...). 0xD0 bytes. */
typedef struct DraggableEntitySettings {
    SimdOctaword f00;
    SimdOctaword name;            /* 0x20 */
    SimdOctaword model;           /* 0x40 */
    SimdOctaword animation;       /* 0x60, or empty */
    SimdOctaword path;            /* 0x80 */
    SimdOctaword tripBehavior;    /* 0xA0 */
    f32 startTime;                  /* 0xC0: "init_pos", place on the path at first */
    b8 halloween;                 /* 0xC4: "b_halloween_c", DraggableEntity_addCollision enters another shape for it */
} DraggableEntitySettings;

/* A model with an origin and an axis. */
typedef struct DraggableEntityMarker {
    SimdVector position, axis;
    void *model;
} DraggableEntityMarker;

/* An object that follows a path and moves who stands on it. 0x390 bytes. */
#ifdef __cplusplus
struct DraggableEntity : Entity {
#else
typedef struct DraggableEntity {
    ENTITY_FIELDS
#endif
    s32 f58;                        /* 0x058: query("iDraggalbe") gives the address */
#ifdef __cplusplus
    TriggerPart trigger;            /* 0x05C */
#else
    u8 trigger[0x18];
#endif
    u8 pad74[0x80 - 0x74];
    DraggableEntitySettings settings; /* 0x080 */
    void *model;                    /* 0x150 */
    u8 pad154[0x160 - 0x154];
    DraggableEntityMarker marker;   /* 0x160 */
    s32 pathId;                     /* 0x190 */
    f32 time;                       /* 0x194 */
    f32 f198;                       /* 0x198: counts up from 1000 */
    u8 pad19C[0x1A0 - 0x19C];
    SimdVector world[4];            /* 0x1A0 */
    SimdVector drag[4];             /* 0x1E0: moves who stands on it; getMatrix("drag") */
    f32 dragTime;                   /* 0x220: drag follows the path only when this is above 0.2 */
    u8 pad224[0x230 - 0x224];
    void *path[12] __attribute__((aligned(16))); /* 0x230: what follows the path (PathMotion_construct makes it) */
    s32 f260;
    struct EntityStateMachine *states;     /* 0x264: VWaitingIdle or VFix at first */
    u8 pad268[0x270 - 0x268];
    DraggableEntityTransform transform; /* 0x270: below world */
    SimdVector origin;              /* 0x2E0 */
    SimdVector playerPosition;      /* 0x2F0: where the player touched it */
    f32 f300, f304, f308;
    b8 f30C;
    s32 f310;                       /* 0x310: pathId at first */
    u8 pad314[0x320 - 0x314];
    SimdVector f320;
    s32 frames;                     /* 0x330 */
    f32 startGroundDistance;        /* 0x334: groundDistance in the first frame */
    f32 groundDistance;             /* 0x338: to what is below it, 0 if nothing is near */
    u8 pad33C[0x340 - 0x33C];
    SimdVector change[4];           /* 0x340: preDraw multiplies it with world */
    b8 touched;                     /* 0x380 */
    b8 fixed;                       /* 0x381: stays in the state VFix */
    u8 pad382[0x390 - 0x382];
#ifdef __cplusplus

    DraggableEntity(const DraggableEntitySettings &settings);
    virtual ~DraggableEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void draw();
    virtual void interact();
    virtual void update();
};
#else
} DraggableEntity;
#endif

#endif
