#ifndef GAME_MODELS_ANIM_SEQUENCES_H
#define GAME_MODELS_ANIM_SEQUENCES_H

#include "game/types.h"

/* 0x40 bytes. Table of virtual functions: AnimSequences_vtable. */
typedef struct AnimSequences {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0x10 - 0x4];
    SimdVector lo;                      /* 0x10: also name */
    SimdVector hi;                      /* 0x20 */
    void *tail;                         /* 0x30: also owner */
    void *table;                        /* 0x34: also names */
    u8 *matches;                        /* 0x38: also flags */
    s32 count;                          /* 0x3C */
} AnimSequences;

#endif
