#ifndef GAME_MGS_MGSCODEC_SCENE_H
#define GAME_MGS_MGSCODEC_SCENE_H

#include "game/types.h"

/* 0x50 bytes. Table of virtual functions: MGSCodecScene_vtable. */
typedef struct MGSCodecScene {
    const void *vtable;                 /* 0x00 */
    u8 unknown_4;                       /* 0x04 */
    u8 pad05[0x8 - 0x5];
    void *unknown_8;                    /* 0x08 */
    void *unknown_C;                    /* 0x0C */
    s32 unknown_10;                     /* 0x10 */
    u8 pad14[0x20 - 0x14];
    SimdVector unknown_20;              /* 0x20 */
    SimdVector unknown_30;              /* 0x30 */
    s32 state;                          /* 0x40 */
    u8 pad44[0x50 - 0x44];
} MGSCodecScene;

#endif
