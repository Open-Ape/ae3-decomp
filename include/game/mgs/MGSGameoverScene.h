#ifndef GAME_MGS_MGSGAMEOVER_SCENE_H
#define GAME_MGS_MGSGAMEOVER_SCENE_H

#include "game/types.h"

/* 0x14 bytes. Table of virtual functions: MGSGameoverScene_vtable. */
typedef struct MGSGameoverScene {
    const void *vtable;                 /* 0x00 */
    u8 unknown_4;                       /* 0x04 */
    u8 pad05[0x8 - 0x5];
    void *task;                         /* 0x08 */
    s32 step;                           /* 0x0C */
    u8 active;                          /* 0x10 */
    u8 pad11[0x14 - 0x11];
} MGSGameoverScene;

#endif
