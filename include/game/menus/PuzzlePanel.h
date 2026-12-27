#ifndef GAME_MENUS_PUZZLE_PANEL_H
#define GAME_MENUS_PUZZLE_PANEL_H

#include "game/types.h"

struct Host;

/* 0x180 bytes. Table of virtual functions: PuzzlePanel_vtable. */
typedef struct PuzzlePanel {
    const void *vtable;                 /* 0x00 */
    s32 count;                          /* 0x04 */
    s32 index;                          /* 0x08 */
    s32 unknown_C;                      /* 0x0C */
    u8 done;                            /* 0x10 */
    u8 pad11[0x14 - 0x11];
    s32 kind;                           /* 0x14 */
    s32 first;                          /* 0x18 */
    char name[64];                      /* 0x1C */
    void *child;                        /* 0x5C */
    struct Host *parent;                /* 0x60: also host */
    u8 pad64[0x70 - 0x64];
    SimdOctaword result;                /* 0x70 */
    u8 pad90[0xD0 - 0x90];
    SimdOctaword confirm;               /* 0xD0 */
    SimdOctaword reject;                /* 0xF0 */
    SimdOctaword image;                 /* 0x110 */
    s32 handle;                         /* 0x130 */
    s32 previous;                       /* 0x134 */
    const char *part;                   /* 0x138: also name */
    u8 closing;                         /* 0x13C */
    u8 pad13D[0x140 - 0x13D];
    f32 fade;                           /* 0x140: also fade_value */
    f32 fade_step;                      /* 0x144 */
    f32 fade_target;                    /* 0x148 */
    s32 fade_mode;                      /* 0x14C */
    f32 fade_rate;                      /* 0x150 */
    u8 fade_wrap;                       /* 0x154 */
    u8 pad155[0x160 - 0x155];
    SimdVector position;                /* 0x160 */
    s32 delay;                          /* 0x170 */
    u8 pad174[0x180 - 0x174];
} PuzzlePanel;

#endif
