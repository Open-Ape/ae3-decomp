#ifndef GAME_ENEMIES_ENEMY_EVENT_MOTION_H
#define GAME_ENEMIES_ENEMY_EVENT_MOTION_H

#include "game/types.h"

/* Table of virtual functions: enemy_EventMotion_vtable. */
typedef struct enemy_EventMotion {
    const void *vtable;                 /* 0x00 */
    void *owner;                        /* 0x04 */
    void *linkVt;                       /* 0x08 */
    struct enemy_EventMotion *self;            /* 0x0C */
    void *owner2;                       /* 0x10 */
    s32 unknown_14;                     /* 0x14 */
    u8 pad18[0x1C - 0x18];
    s32 unknown_1C;                     /* 0x1C */
    s32 unknown_20;                     /* 0x20 */
    s32 unknown_24;                     /* 0x24 */
    s32 unknown_28;                     /* 0x28 */
    s32 unknown_2C;                     /* 0x2C */
} enemy_EventMotion;

#endif
