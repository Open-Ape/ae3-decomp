#ifndef GAME_ENTITY_CONTELAUNCHERENTITY_H
#define GAME_ENTITY_CONTELAUNCHERENTITY_H

#include "game/entity.h"

struct ConteCommand;
struct ConteModel;

/* The scene that it plays. */
typedef struct ConteScene {
    void **methods;
    b8 wasRunning, running;       /* 0x04 */
    u8 pad06[0x1C - 6];
    s32 step;                       /* 0x1C: 4 starts the second motions, 6 ends them */
    u8 pad20[0x250 - 0x20];
} ConteScene;

/* The place that starts the scene. */
typedef struct ConteArea {
    const void *methods;
    ConteScene *scene;
    b8 wasRunning;                /* 0x08 */
    b8 enabled, finished;         /* 0x09 */
    u8 pad0B[5];
    SimdVector matrix[4];         /* 0x10 */
    void *camera;                   /* 0x50 */
    u8 pad54[0xC];
} ConteArea;

#ifdef __cplusplus
/* The last eight hits, so that one blow counts once. */
struct ConteHits {
    Hit entry[8];
    s32 next;
};
#endif

/* Starts a short scene with monkeys when its trigger is on: reads the actors of the stage's script and makes their models. */
#ifdef __cplusplus
struct ConteLauncherEntity : Entity {
#else
typedef struct ConteLauncherEntity {
    ENTITY_FIELDS
#endif
    const void *partMethods;        /* 0x58: the part that query gives out */
    struct ConteLauncherEntity *partOwner; /* 0x5C */
    ConteScene scene;               /* 0x60 */
    ConteArea area;                 /* 0x2B0 */
#ifdef __cplusplus
    ConteHits hits;                 /* 0x310 */
#else
    u8 hits[0x290];
#endif
    b8 triggered;                   /* 0x5A0: state of the trigger in the last frame */
    s32 commandCount;               /* 0x5A4 */
    struct ConteCommand **commands;        /* 0x5A8: lines of the script */
    struct ConteCommand *cameraCommand;    /* 0x5AC */
    f32 cameraValue;                /* 0x5B0: argument of the line "camera" */
    s32 modelCount;                 /* 0x5B4 */
    struct ConteModel **models;            /* 0x5B8 */
    s32 *secondMotions;             /* 0x5BC: number of the second motion of each model, or -1 */
    b8 enabled, finished;           /* 0x5C0 */
    u8 pad5C2[0x5D0 - 0x5C2];
    SimdVector matrix[4];           /* 0x5D0 */
    void *trigger;                  /* 0x610 */
    u8 pad614[0x620 - 0x614];
#ifdef __cplusplus

    ConteLauncherEntity(const simd::Octaword &name);
    virtual ~ConteLauncherEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} ConteLauncherEntity;
#endif
                                 /* 0x620 */

#endif
