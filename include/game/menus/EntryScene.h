#ifndef GAME_MENUS_ENTRY_SCENE_H
#define GAME_MENUS_ENTRY_SCENE_H

#include "game/types.h"

/* 0x240 bytes. Table of virtual functions: EntryScene_vtable. */
typedef struct EntryScene {
    const void *vtable;                 /* 0x00 */
    u8 unknown_4;                       /* 0x04 */
    u8 pad05[0x10 - 0x5];
    s32 menu;                           /* 0x10 */
    u8 pad14[0x120 - 0x14];
    u8 closing;                         /* 0x120 */
    u8 pad121[0x1E0 - 0x121];
    SimdOctaword name;                  /* 0x1E0 */
    u8 pad200[0x210 - 0x200];
    SimdOctaword entry;                 /* 0x210 */
    u8 unknown_230;                     /* 0x230 */
    u8 pad231[0x240 - 0x231];
} EntryScene;

#endif
