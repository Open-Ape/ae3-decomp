#ifndef GAME_ENEMIES_ENEMY_MOVE2_H
#define GAME_ENEMIES_ENEMY_MOVE2_H

#include "game/types.h"

/* Table of virtual functions: enemy_Move2_vtable. */
typedef struct enemy_Move2 {
    const void *vtable;                 /* 0x00 */
    void *owner;                        /* 0x04 */
    s32 unknown_8;                      /* 0x08 */
    s32 unknown_C;                      /* 0x0C */
    SimdVector from;                    /* 0x10 */
    SimdVector to;                      /* 0x20 */
    SimdVector last;                    /* 0x30 */
    f32 time;                           /* 0x40 */
    f32 speed;                          /* 0x44 */
    b8 collide;                         /* 0x48 */
    b8 snap;                            /* 0x49 */
    b8 hold;                            /* 0x4A */
} enemy_Move2;

#endif
