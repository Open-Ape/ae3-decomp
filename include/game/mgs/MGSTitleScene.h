#ifndef GAME_MGS_MGSTITLE_SCENE_H
#define GAME_MGS_MGSTITLE_SCENE_H

#include "game/types.h"

/* 0x20 bytes. Table of virtual functions: MGSTitleScene_vtable. */
typedef struct MGSTitleScene {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0x8 - 0x4];
    s32 flags;                          /* 0x08 */
    void *object;                       /* 0x0C */
    s32 id;                             /* 0x10 */
    u8 *unknown_14;                     /* 0x14 */
    s32 unknown_18;                     /* 0x18 */
    u8 *unknown_1C;                     /* 0x1C */
} MGSTitleScene;

#endif
