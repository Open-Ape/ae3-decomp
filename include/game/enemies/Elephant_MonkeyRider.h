#ifndef GAME_ENEMIES_ELEPHANT_MONKEY_RIDER_H
#define GAME_ENEMIES_ELEPHANT_MONKEY_RIDER_H

#include "game/types.h"

/* Table of virtual functions: Elephant_MonkeyRider_vtable. */
typedef struct Elephant_MonkeyRider {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0x8 - 0x4];
    void *unknown_8;                    /* 0x08 */
    s32 unknown_C;                      /* 0x0C */
    f32 unknown_10;                     /* 0x10 */
} Elephant_MonkeyRider;

#endif
