#ifndef GAME_MENUS_MUSIC_VIEWER_H
#define GAME_MENUS_MUSIC_VIEWER_H

#include "game/types.h"

/* 0x180 bytes. Table of virtual functions: MusicViewer_vtable. */
typedef struct MusicViewer {
    const void *vtable;                 /* 0x00 */
    u8 unknown_4;                       /* 0x04 */
    u8 pad05[0x8 - 0x5];
    void *unknown_8;                    /* 0x08 */
    u8 pad0C[0x14 - 0xC];
    s32 unknown_14;                     /* 0x14 */
    u8 pad18[0x140 - 0x18];
    s32 unknown_140;                    /* 0x140 */
    s32 unknown_144;                    /* 0x144 */
    s32 state;                          /* 0x148 */
    f32 unknown_14C;                    /* 0x14C */
    s32 unknown_150;                    /* 0x150 */
    s32 unknown_154;                    /* 0x154 */
    s32 unknown_158;                    /* 0x158 */
    u8 pad15C[0x160 - 0x15C];
    SimdVector unknown_160;             /* 0x160 */
    SimdVector unknown_170;             /* 0x170 */
} MusicViewer;

#endif
