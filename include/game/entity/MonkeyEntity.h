#ifndef GAME_ENTITY_MONKEYENTITY_H
#define GAME_ENTITY_MONKEYENTITY_H

#include "game/entity.h"

/* The last eight hits, so that one blow counts once. */
struct MonkeyHits {
    Hit entry[8];
    s32 next;
};

/* A monkey as an object of the game world. What it does is decided by brain. */
struct MonkeyEntity : Entity {
    const void *partMethods;    /* 0x58: the part that query gives out as "monkey" */
    MonkeyEntity *partOwner;    /* 0x5C */
    void *body;                 /* 0x60: model, health, flags */
    void *brain;                /* 0x64 */
    void *hitTable;             /* 0x68: what each kind of hit does */
    u8 pad6C[4];
    MonkeyHits hits;            /* 0x70 */

    MonkeyEntity(const simd::Octaword &name, s32 brain, u128 position, u128 direction, s32 speed, s32 a, s32 b, s32 c);
    virtual ~MonkeyEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};                              /* 0x300 */

#endif
