#ifndef GAME_ENEMIES_SKY_GENERATOR_PATH_SOURCE_H
#define GAME_ENEMIES_SKY_GENERATOR_PATH_SOURCE_H

#include "game/types.h"

struct NodePath;

/* Table of virtual functions: SkyGeneratorPathSource_vtable. */
typedef struct SkyGeneratorPathSource {
    const void *vtable;                 /* 0x00 */
    struct NodePath *owner;             /* 0x04: also path, actor */
    s32 index;                          /* 0x08 */
    s32 next;                           /* 0x0C */
    b8 valid;                           /* 0x10: also saved */
    u8 pad11[0x14 - 0x11];
    s32 savedA;                         /* 0x14: also sa */
    s32 savedB;                         /* 0x18: also sb */
    u8 pad1C[0x20 - 0x1C];
    SimdOctaword saved;                 /* 0x20: also pos */
} SkyGeneratorPathSource;

#endif
