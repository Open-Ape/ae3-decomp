#ifndef GAME_MGS_MGSENDING_SCENE_H
#define GAME_MGS_MGSENDING_SCENE_H

#include "game/types.h"

/* 0x18 bytes. Table of virtual functions: MGSEndingScene_vtable. */
typedef struct MGSEndingScene {
    const void *vtable;                 /* 0x00 */
    u8 unknown_4;                       /* 0x04 */
    u8 pad05[0x8 - 0x5];
    s32 unknown_8;                      /* 0x08 */
    void *unknown_C;                    /* 0x0C */
    void *unknown_10;                   /* 0x10 */
    s32 unknown_14;                     /* 0x14 */
} MGSEndingScene;

#endif
