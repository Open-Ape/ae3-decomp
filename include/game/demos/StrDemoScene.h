#ifndef GAME_DEMOS_STR_DEMO_SCENE_H
#define GAME_DEMOS_STR_DEMO_SCENE_H

#include "game/types.h"

/* 0x60 bytes. Table of virtual functions: StrDemoScene_vtable. */
typedef struct StrDemoScene {
    const void *vtable;                 /* 0x00 */
    u8 unknown_4;                       /* 0x04 */
    u8 pad05[0x10 - 0x5];
    SimdVector unknown_10;              /* 0x10 */
    SimdVector unknown_20;              /* 0x20 */
    b8 active;                          /* 0x30 */
    u8 pad31[0x34 - 0x31];
    s32 next;                           /* 0x34 */
    void *unknown_38;                   /* 0x38 */
    s32 frames;                         /* 0x3C */
    s32 wait;                           /* 0x40 */
    u32 unknown_44;                     /* 0x44 */
    s32 state;                          /* 0x48 */
    s32 unknown_4C;                     /* 0x4C */
    u8 group[16];                       /* 0x50 */
} StrDemoScene;

#endif
