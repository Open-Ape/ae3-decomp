#ifndef GAME_OBJECTS_BREATH_PUFF_H
#define GAME_OBJECTS_BREATH_PUFF_H

#include "game/types.h"

/* 0x310 bytes. Table of virtual functions: BreathPuff_vtable. */
typedef struct BreathPuff {
    const void *vtable;                 /* 0x00 */
    u8 flag;                            /* 0x04 */
    u8 pad05[0x8 - 0x5];
    s32 id;                             /* 0x08 */
    void *manager;                      /* 0x0C */
    SimdVector settings[19];            /* 0x10 */
    u8 entries[448];                    /* 0x140 */
    s16 first;                          /* 0x300 */
    s16 second;                         /* 0x302 */
    s32 count;                          /* 0x304 */
    u8 active;                          /* 0x308 */
    u8 pad309[0x310 - 0x309];
} BreathPuff;

#endif
