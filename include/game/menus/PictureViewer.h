#ifndef GAME_MENUS_PICTURE_VIEWER_H
#define GAME_MENUS_PICTURE_VIEWER_H

#include "game/types.h"

/* 0x190 bytes. Table of virtual functions: PictureViewer_vtable. */
typedef struct PictureViewer {
    const void *vtable;                 /* 0x00 */
    u8 closed;                          /* 0x04 */
    u8 pad05[0x8 - 0x5];
    void *owner;                        /* 0x08 */
    s32 base;                           /* 0x0C */
    s32 count;                          /* 0x10 */
    s32 index;                          /* 0x14 */
    u8 pad18[0x60 - 0x18];
    SimdOctaword close;                 /* 0x60 */
    u8 pad80[0xC0 - 0x80];
    SimdOctaword change;                /* 0xC0 */
    SimdVector unknown_E0;              /* 0xE0 */
    SimdVector unknown_F0;              /* 0xF0 */
    u8 pad100[0x120 - 0x100];
    SimdVector unknown_120;             /* 0x120 */
    SimdVector unknown_130;             /* 0x130 */
    s32 first;                          /* 0x140 */
    s32 second;                         /* 0x144 */
    s32 key;                            /* 0x148 */
    s32 pending;                        /* 0x14C */
    s32 current;                        /* 0x150 */
    s32 offset;                         /* 0x154 */
    s32 unknown_158;                    /* 0x158 */
    u8 ready;                           /* 0x15C */
    u8 closing;                         /* 0x15D */
    u8 active;                          /* 0x15E */
    u8 pad15F[0x160 - 0x15F];
    f32 scale;                          /* 0x160: also scale_value */
    f32 scale_step;                     /* 0x164 */
    f32 scale_target;                   /* 0x168 */
    s32 scale_mode;                     /* 0x16C */
    f32 scale_rate;                     /* 0x170 */
    u8 scale_wrap;                      /* 0x174 */
    u8 pad175[0x178 - 0x175];
    f32 shift;                          /* 0x178: also shift_value */
    f32 shift_step;                     /* 0x17C */
    f32 shift_target;                   /* 0x180 */
    s32 shift_mode;                     /* 0x184 */
    f32 shift_rate;                     /* 0x188 */
    u8 shift_wrap;                      /* 0x18C */
    u8 pad18D[0x190 - 0x18D];
} PictureViewer;

#endif
