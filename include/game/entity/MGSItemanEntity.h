#ifndef GAME_ENTITY_MGSITEMANENTITY_H
#define GAME_ENTITY_MGSITEMANENTITY_H

#include "game/entity.h"

/* An item that lies in the stage and turns. */
typedef struct MGSItemanItem {
    SimdVector position;
    SimdVector offset;        /* 0x10 */
    struct MGSItemanItem *next;        /* 0x20 */
    void *model;                /* 0x24 */
    s32 id;                     /* 0x28 */
    s32 timer;                  /* 0x2C */
    f32 angle;                  /* 0x30 */
    u32 flags;                  /* 0x34: 0x8000 = not drawn */
} MGSItemanItem;

/* Holds all items that lie in the stage. Size 0x70. */
#ifdef __cplusplus
struct MGSItemanEntity : Entity {
#else
typedef struct MGSItemanEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x5C - 0x58];
    MGSItemanItem *items;       /* 0x5C: list */
    s32 i60;
    u8 pad64[0x70 - 0x64];
#ifdef __cplusplus

    MGSItemanEntity();
    virtual ~MGSItemanEntity() throw();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} MGSItemanEntity;
#endif

#endif
