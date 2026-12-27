#ifndef GAME_ENEMIES_ENEMY_MONKEY_RIDER_H
#define GAME_ENEMIES_ENEMY_MONKEY_RIDER_H

#include "game/types.h"

/* Table of virtual functions: enemy_MonkeyRider_vtable. */
typedef struct enemy_MonkeyRider {
    const void *vtable;                 /* 0x00 */
    s32 unknown_4;                      /* 0x04 */
    void *anim;                         /* 0x08 */
    void *table;                        /* 0x0C */
    u8 pad10[0x2A0 - 0x10];
    f32 unknown_2A0;                    /* 0x2A0 */
    u8 pad2A4[0x2F0 - 0x2A4];
    s16 a2F0;                           /* 0x2F0 */
    s16 unknown_2F2;                    /* 0x2F2 */
} enemy_MonkeyRider;

#endif
