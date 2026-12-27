#ifndef GAME_MENUS_LANGUAGE_SELECT_SCENE_H
#define GAME_MENUS_LANGUAGE_SELECT_SCENE_H

#include "game/types.h"

/* 0xE0 bytes. Table of virtual functions: LanguageSelectScene_vtable. */
typedef struct LanguageSelectScene {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0x8 - 0x4];
    s32 unknown_8;                      /* 0x08 */
    s32 unknown_C;                      /* 0x0C */
    s32 unknown_10;                     /* 0x10 */
    u8 pad14[0x18 - 0x14];
    s32 unknown_18;                     /* 0x18 */
    u8 pad1C[0x2C - 0x1C];
    u8 unknown_2C;                      /* 0x2C */
    u8 pad2D[0xD0 - 0x2D];
    s32 language;                       /* 0xD0 */
    u8 padD4[0xE0 - 0xD4];
} LanguageSelectScene;

#endif
