#ifndef GAME_ENTITY_MGSITEMANENTITY_H
#define GAME_ENTITY_MGSITEMANENTITY_H

#include "game/entity.h"

/* An item that lies in the stage and turns. */
struct MGSItemanItem {
    simd::Vector position;
    simd::Vector offset;        /* 0x10 */
    MGSItemanItem *next;        /* 0x20 */
    void *model;                /* 0x24 */
    s32 id;                     /* 0x28 */
    s32 timer;                  /* 0x2C */
    f32 angle;                  /* 0x30 */
    u32 flags;                  /* 0x34: 0x8000 = not drawn */
};

/* Holds all items that lie in the stage. Size 0x70. */
struct MGSItemanEntity : Entity {
    u8 pad58[4];
    MGSItemanItem *items;       /* 0x5C: list */
    s32 i60;

    MGSItemanEntity();
    virtual ~MGSItemanEntity() throw();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};

#endif
