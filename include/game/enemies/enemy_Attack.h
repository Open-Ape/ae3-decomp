#ifndef GAME_ENEMIES_ENEMY_ATTACK_H
#define GAME_ENEMIES_ENEMY_ATTACK_H

#include "game/types.h"

struct Model;

/* Table of virtual functions: enemy_Attack_vtable. */
typedef struct enemy_Attack {
    const void *vtable;                 /* 0x00 */
    struct Model *actor;                /* 0x04: also model */
    void *task;                         /* 0x08 */
    u8 pad0C[0x10 - 0xC];
    SimdVector start;                   /* 0x10 */
    SimdVector position;                /* 0x20 */
    SimdVector previous;                /* 0x30 */
    u8 pad40[0x4C - 0x40];
    f32 forward_rise;                   /* 0x4C */
    f32 forward_fall;                   /* 0x50 */
    u8 pad54[0x60 - 0x54];
    f32 height_rise;                    /* 0x60 */
    f32 height_fall;                    /* 0x64 */
    f32 distance;                       /* 0x68 */
    f32 lift;                           /* 0x6C */
    b8 returning;                       /* 0x70 */
    u8 pad71[0x74 - 0x71];
    f32 time;                           /* 0x74 */
    f32 delay;                          /* 0x78 */
} enemy_Attack;

#endif
