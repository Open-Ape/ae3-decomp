#ifndef GAME_ENTITY_DUMMYMONKEYENTITY_H
#define GAME_ENTITY_DUMMYMONKEYENTITY_H

#include "game/entity.h"

struct DummyMonkeyModel {
    u8 pad00[0x40];
    simd::Vector position, direction;   /* 0x40 */
    u8 pad60[0x20];
    simd::Vector scale;                 /* 0x80 */
    u8 pad90[0x11];
    bool active;                        /* 0xA1 */
    u8 padA2[0x180 - 0xA2];
};

/* The last eight hits, so that one blow counts once. */
struct DummyMonkeyHits {
    Hit entry[8];
    s32 next;
};

/* A plush monkey: it waits, dances, and shows when it was hit. */
struct DummyMonkeyEntity : Entity {
    u8 pad58[8];
    const void *partMethods;    /* 0x60: the part that query gives out as "monkey" */
    void *info;                 /* 0x64 */
    bool ending;                /* 0x68: stretches, spins and vanishes */
    u8 pad69[7];
    simd::Vector matrix[4];     /* 0x70: its new place */
    bool moved;                 /* 0xB0: matrix is new */
    u8 padB1[0xF];
    void **triggerMethods;      /* 0xC0: the part that query gives out as "Trigger" */
    bool triggered;             /* 0xC4 */
    s32 triggerOn, triggerOff;  /* 0xC8 */
    f32 triggerTime;            /* 0xD0 */
    u8 padD4[0xC];
    simd::Octaword triggerName; /* 0xE0 */
    s32 target;                 /* 0x100: handle of an object */
    u8 pad104[0xC];
    DummyMonkeyModel model;     /* 0x110 */
    DummyMonkeyHits hits;       /* 0x290 */
    bool hurt;                  /* 0x520: was hit since the last update */
    f32 remaining;              /* 0x524: seconds left of the animation */
    f32 time;                   /* 0x528: since ending began */
    f32 f52C;

    DummyMonkeyEntity(const simd::Octaword &name, u128 position, u128 direction, const simd::Octaword *triggerName);
    virtual ~DummyMonkeyEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void update();
};                              /* 0x530 */

#endif
