#ifndef GAME_MENUS_STAGE_CLEAR_SCENE_H
#define GAME_MENUS_STAGE_CLEAR_SCENE_H

#include "game/types.h"

struct Archive;

/* 0x40 bytes. Table of virtual functions: StageClearScene_vtable. */
typedef struct StageClearScene {
    const void *vtable;                 /* 0x00 */
    u8 unknown_4;                       /* 0x04 */
    u8 pad05[0x10 - 0x5];
    SimdOctaword name;                  /* 0x10: also key */
    struct Archive *archive;            /* 0x30 */
    u8 pad34[0x40 - 0x34];
} StageClearScene;

#endif
