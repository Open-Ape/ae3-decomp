#ifndef GAME_ENTITY_DRAGGABLEENTITY_H
#define GAME_ENTITY_DRAGGABLEENTITY_H

#include "game/entity.h"

struct EntityStateMachine;

/* What query("Trigger") returns: a switch with its own table. */
struct DraggableEntityTrigger {
    const void *vtable;
    bool on;                        /* the state of this frame */
    s32 f08, f0C;                   /* both 9 at first */
    f32 time;
    bool next;                      /* preDraw copies it to on */
};

/* A place in the world; func_0037A1CC makes the matrix from the three vectors. */
struct DraggableEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* What the object is made from: the settings of new_ent("Draggable", ...). 0xD0 bytes. */
struct DraggableEntitySettings {
    simd::Octaword f00;
    simd::Octaword name;            /* 0x20 */
    simd::Octaword model;           /* 0x40 */
    simd::Octaword animation;       /* 0x60, or empty */
    simd::Octaword path;            /* 0x80 */
    simd::Octaword tripBehavior;    /* 0xA0 */
    f32 startTime;                  /* 0xC0: "init_pos", place on the path at first */
    bool halloween;                 /* 0xC4: "b_halloween_c", func_005D6598 enters another shape for it */
};

/* A model with an origin and an axis. */
struct DraggableEntityMarker {
    simd::Vector position, axis;
    void *model;
};

/* An object that follows a path and moves who stands on it. 0x390 bytes. */
struct DraggableEntity : Entity {
    s32 f58;                        /* 0x058: query("iDraggalbe") gives the address */
    DraggableEntityTrigger trigger; /* 0x05C */
    DraggableEntitySettings settings; /* 0x080 */
    void *model;                    /* 0x150 */
    DraggableEntityMarker marker;   /* 0x160 */
    s32 pathId;                     /* 0x190 */
    f32 time;                       /* 0x194 */
    f32 f198;                       /* 0x198: counts up from 1000 */
    simd::Vector world[4];          /* 0x1A0 */
    simd::Vector drag[4];           /* 0x1E0: moves who stands on it; getMatrix("drag") */
    f32 dragTime;                   /* 0x220: drag follows the path only when this is above 0.2 */
    void *path[12] __attribute__((aligned(16))); /* 0x230: what follows the path (func_003809E8 makes it) */
    s32 f260;
    EntityStateMachine *states;     /* 0x264: VWaitingIdle or VFix at first */
    DraggableEntityTransform transform; /* 0x270: below world */
    simd::Vector origin;            /* 0x2E0 */
    simd::Vector playerPosition;    /* 0x2F0: where the player touched it */
    f32 f300, f304, f308;
    bool f30C;
    s32 f310;                       /* 0x310: pathId at first */
    simd::Vector f320;
    s32 frames;                     /* 0x330 */
    f32 startGroundDistance;        /* 0x334: groundDistance in the first frame */
    f32 groundDistance;             /* 0x338: to what is below it, 0 if nothing is near */
    simd::Vector change[4];         /* 0x340: preDraw multiplies it with world */
    bool touched;                   /* 0x380 */
    bool fixed;                     /* 0x381: stays in the state VFix */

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

#endif
