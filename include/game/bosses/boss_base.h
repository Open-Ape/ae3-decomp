#ifndef GAME_BOSSES_BOSS_BASE_H
#define GAME_BOSSES_BOSS_BASE_H

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/entity.h"
#include "game/bosses/boss_matrix.h"

struct Name;    /* the 32 bytes of simd::Octaword; the constructor has this name in its signature */

/* A model without motions, as the scene keeps it. */
struct SceneryModel {
    u8 pad00[0x30];
    u8 visible;             /* 0x30 */
};

/* A model with a skeleton and motions. */
struct PuppetModel {
    u8 pad00[0x80];
    u128 scale;             /* 0x80 */
    u8 pad90[0x180 - 0x90];
    WorldMatrix matrix;     /* 0x180 */
};

/* A member of a boss that moves with it: effects, timers, joints that look at something. */
struct boss_Part {
    virtual void update();         /* 0x00 */
    virtual void unknown_04();     /* 0x04: does nothing in every class */
    virtual ~boss_Part() throw() {} /* 0x08 */
};

/* The parts of one object, in the order in which they were added. */
struct boss_PartList {
    s32 count;
    boss_Part *part[16];

    boss_PartList() : count(0)
    {
        for (s32 i = 0; i < 16; i++) {
            boss_Part **slot = part;
            slot[i] = 0;
        }
    }
};

extern "C" void boss_DebugMenus_construct(struct boss_DebugMenus *self) throw();

/* The eight debug menus of one object. */
struct boss_DebugMenus {
    void *menus;

    boss_DebugMenus() { boss_DebugMenus_construct(this); }
};

/* The tag that all these classes hand to Entity. */
#ifdef VERSION_SCPS_15096
#define BOSS_BASE_TAG "boss::Base"
#else
#define BOSS_BASE_TAG "boss::bossBase"
#endif

/* The two times of a boss, for resetTime, getTime and advance. */
enum boss_Clock {
    BOSS_STATE = 0,         /* since the state began */
    BOSS_STEP = 1           /* since the step within the state began */
};

/*
 * The base class of the bosses, their weapons and their helpers (boss::bossBase).
 *
 * An object is always in one state (stand, walk, shoot, ...) and a state runs through steps: 0, 1, 2, ... Each class has
 * one function for each state. It is called in every frame, asks activeStep() which step runs, does its work and calls
 * boss_bossBase_advance(self, BOSS_STEP) or boss_bossBase_setState to go on. activeStep() is -1 as long as the step waits:
 * for stepDelay to run out, or for the model to finish awaitedMotion.
 */
struct boss_bossBase : Entity {
    s32 bossState;          /* 0x58: the number of the state */
    s32 previousState;      /* 0x5C */
    s32 step;               /* 0x60: the number of the step within the state */
    f32 stateTime;          /* 0x64: seconds since the state began */
    f32 stepTime;           /* 0x68: seconds since the step began and stepDelay ran out */
    f32 stepDelay;          /* 0x6C: seconds until the step begins */
    f32 pause;              /* 0x70: while it runs, the model and the times above stand still */
    const char *awaitedMotion; /* 0x74: the motion that awaitsMotion waits for; 0 for any */
    bool awaitsMotion;      /* 0x78: the step begins when model has played awaitedMotion */
    bool unknown_79;        /* 0x79: preDraw hands the scenery to ModelCollision_submit */
    bool entersShapes;      /* 0x7A: preDraw enters the shapes of the scenery for hit tests (probably) */
    bool unknown_7B;
    f32 cooldown;           /* 0x7C: seconds, runs down also during a pause */
    bool blinks;            /* 0x80 */
    u8 pad81[3];
    s32 unknown_84;
    s32 blinkFrames;        /* 0x88: counted up while it blinks */
    f32 blinkTime;          /* 0x8C: seconds; a boss blinks after a hit */
    f32 blinkDelay;         /* 0x90: seconds until blinkTime begins to run */
    boss_DebugMenus debugMenus; /* 0x94 */
    boss_PartList parts;    /* 0x98: they move with each update */
    SceneryModel *scenery;  /* 0xDC */
    PuppetModel *model;     /* 0xE0 */
    u8 padE4[0xF0 - 0xE4];
    simd::Vector origin;    /* 0xF0: origin, direction and scale make the world matrix */
    simd::Vector direction; /* 0x100: where it looks */
    simd::Vector scale;     /* 0x110 */
    f32 frameTime;          /* 0x120: seconds per frame */

    boss_bossBase(const Name *name, s128 origin, s32 kind);

    virtual ~boss_bossBase() throw();
    virtual void preDraw();
    virtual void update();
    virtual WorldMatrix getWorldMatrix(); /* 0x2C */
    virtual void preDrawWithoutModel(); /* 0x30: called by preDraw if there is neither model nor scenery */
    virtual void doUpdate();            /* 0x34: called by update */
    virtual void doPreDraw();           /* 0x38: called by preDraw */
    virtual const char *getStateName(s32 state); /* 0x3C: the name of a state, for the debug display */

    /* The step that runs now, or -1 while the object waits. */
    s32 activeStep() const
    {
        s32 value = -1;
        if (!awaitsMotion && !(stepDelay > 0.0f))
            value = step;
        return value;
    }
};

/* sizeof is 0x130, but a class below it begins with its own members at 0x124. */

extern "C" {
void boss_bossBase_construct_base(boss_bossBase *self, const Name *name, s128 origin, s32 kind);
void boss_bossBase_destruct_base(boss_bossBase *self);
/* Begins a state. Without resetStep it goes on at the step with the same number. */
void boss_bossBase_setState(boss_bossBase *self, s32 state, bool resetStep);
void boss_bossBase_setStep(boss_bossBase *self, s32 step);
void boss_bossBase_resetTime(boss_bossBase *self, s32 clock);
/* Goes on to the state or the step with the next number. */
void boss_bossBase_advance(boss_bossBase *self, s32 clock);
f32 boss_bossBase_getTime(boss_bossBase *self, s32 clock);
void boss_bossBase_releaseModels(boss_bossBase *self);
SceneryModel *boss_bossBase_createScenery(boss_bossBase *self, const char *scene, const char *object);
void boss_bossBase_removeScenery(boss_bossBase *self, SceneryModel *model);
void boss_PartList_update(boss_PartList *self);
}

#endif
