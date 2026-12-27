#ifndef GAME_SCREEN_TASK_H
#define GAME_SCREEN_TASK_H

#include "game/types.h"

/* The task of game/screen/menu_parts.h for sources that declare its functions in their own way. Everything else includes menu_parts.h, which
 * explains the fields: current is handler, slots is stepIndex, values is steps. */
typedef struct Task {
    const void *vtable;                 /* 0x00 */
    s32 unknown_4;                      /* 0x04 */
    u8 pad08[0x10 - 0x8];
    SimdVector unknown_10;              /* 0x10 */
    void *a_prev;                       /* 0x20 */
    void *a_next;                       /* 0x24 */
    s32 a_extra;                        /* 0x28 */
    s32 unknown_2C;                     /* 0x2C */
    void *b_prev;                       /* 0x30 */
    void *b_next;                       /* 0x34 */
    s32 b_extra;                        /* 0x38 */
    s32 unknown_3C;                     /* 0x3C */
    s32 current;                        /* 0x40: also index, idx, slot */
    s32 slots[8];                       /* 0x44: also sub */
    s32 values[8][8];                   /* 0x64 */
    s32 unknown_164[8][8];              /* 0x164 */
    s32 state[8];                       /* 0x264: also kind */
    s32 slot;                           /* 0x284 */
    s32 unknown_288;                    /* 0x288 */
    s32 unknown_28C;                    /* 0x28C */
    u8 pad290[0x324 - 0x290];
    s32 pending;                        /* 0x324 */
    s32 value;                          /* 0x328 */
    u8 pad32C[0x330 - 0x32C];
} Task;

#endif
