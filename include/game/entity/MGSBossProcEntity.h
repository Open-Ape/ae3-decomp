#ifndef GAME_ENTITY_MGSBOSSPROCENTITY_H
#define GAME_ENTITY_MGSBOSSPROCENTITY_H

#include "game/entity.h"

/* Runs the functions of one kind of boss fight as long as the boss exists. Size 0xC0. */
#ifdef __cplusplus
struct MGSBossProcEntity : Entity {
#else
typedef struct MGSBossProcEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SimdOctaword targetName;    /* 0x60 */
    u8 work[0x30];              /* 0x80: for the functions of the kind */
    s32 bossKind;               /* 0xB0: selects the functions */
    s32 playerState;            /* 0xB4 */
    Entity *target;             /* 0xB8: found by its name in every frame */
    s32 step;                   /* 0xBC: below 0 until the start function was called */
#ifdef __cplusplus

    MGSBossProcEntity();
    virtual ~MGSBossProcEntity() throw();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};
#else
} MGSBossProcEntity;
#endif

#endif
