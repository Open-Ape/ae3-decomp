#ifndef GAME_MENUS_HINT_VIEWER_H
#define GAME_MENUS_HINT_VIEWER_H

#include "game/types.h"

/* 0x180 bytes. Table of virtual functions: HintViewer_vtable. */
typedef struct HintViewer {
    const void *vtable;                 /* 0x00 */
    u8 closed;                          /* 0x04 */
    u8 pad05[0x8 - 0x5];
    void *owner;                        /* 0x08 */
    u8 pad0C[0x14 - 0xC];
    s32 page;                           /* 0x14 */
    u8 pad18[0x60 - 0x18];
    SimdOctaword close;                 /* 0x60 */
    u8 pad80[0xC0 - 0x80];
    SimdOctaword change;                /* 0xC0 */
    SimdVector unknown_E0;              /* 0xE0 */
    SimdVector unknown_F0;              /* 0xF0 */
    SimdVector unknown_100;             /* 0x100 */
    SimdVector unknown_110;             /* 0x110 */
    u8 pad120[0x140 - 0x120];
    s32 unknown_140;                    /* 0x140 */
    s32 unknown_144;                    /* 0x144 */
    s32 key;                            /* 0x148 */
    s32 pending;                        /* 0x14C */
    s32 current;                        /* 0x150 */
    u8 ready;                           /* 0x154 */
    u8 active;                          /* 0x155 */
    u8 pad156[0x158 - 0x156];
    s32 base;                           /* 0x158 */
    s32 unknown_15C;                    /* 0x15C */
    s32 index;                          /* 0x160 */
    s32 count;                          /* 0x164 */
    f32 scale;                          /* 0x168 */
    f32 unknown_16C;                    /* 0x16C */
    f32 unknown_170;                    /* 0x170 */
    s32 unknown_174;                    /* 0x174 */
    f32 unknown_178;                    /* 0x178 */
    u8 unknown_17C;                     /* 0x17C */
    u8 pad17D[0x180 - 0x17D];
} HintViewer;

#endif
