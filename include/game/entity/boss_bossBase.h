#ifndef GAME_ENTITY_BOSS_BOSSBASE_H
#define GAME_ENTITY_BOSS_BOSSBASE_H

#include "game/entity.h"

struct Name;    /* the 32 bytes of simd::Octaword; the constructor has this name in its signature */

/* The base class of the bosses, their weapons and their helpers (boss::bossBase). An object runs through states, and each
 * state through steps: boss_bossBase_setState sets the state, boss_bossBase_advance goes on to the next state or step, boss_bossBase_getTime gives
 * the time since the last change. */
struct boss_bossBase : Entity {
    s32 bossState;          /* 0x58: the number of the state */
    s32 previousState;      /* 0x5C */
    s32 step;               /* 0x60: the number of the step within the state */
    f32 stateTime;          /* 0x64 */
    f32 stepTime;           /* 0x68: begins when stepDelay is over */
    f32 stepDelay;          /* 0x6C */
    f32 pause;              /* 0x70: while it runs, the other times stand still */
    const char *awaitedMotion; /* 0x74 */
    bool awaitsMotion;      /* 0x78: until model has played awaitedMotion */
    bool f79, f7A;          /* 0x79: preDraw hands the scenery to ModelCollision_submit and SensorSet_submit */
    bool f7B;
    f32 cooldown;           /* 0x7C: runs down also during a pause */
    bool blinks;            /* 0x80 */
    u8 pad81[3];
    s32 f84;
    s32 blinkFrames;        /* 0x88 */
    f32 blinkTime;          /* 0x8C */
    f32 blinkDelay;         /* 0x90: runs down before blinkTime does */
    void *f94;
    s32 partCount;          /* 0x98 */
    void *parts[16];        /* 0x9C: members that move with each update */
    void *scenery;          /* 0xDC: a model without motions */
    void *model;            /* 0xE0: a model with motions */
    u8 padE4[0xF0 - 0xE4];
    simd::Vector origin;    /* 0xF0: position, direction and scale make the world matrix */
    simd::Vector direction; /* 0x100 */
    simd::Vector scale;     /* 0x110 */
    f32 frameTime;          /* 0x120: seconds per frame */

    boss_bossBase(const Name *name, s128 origin, s32 kind);

    virtual ~boss_bossBase() throw();
    virtual void preDraw();
    virtual void update();
    virtual Matrix getWorldMatrix();    /* 0x2C */
    virtual void virtual_30();
    virtual void doUpdate();            /* 0x34: called by update */
    virtual void doPreDraw();           /* 0x38: called by preDraw */
    virtual const char *getStateName(); /* 0x3C */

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

#endif
