#ifndef GAME_TEXT_CTITLED_WIN_H
#define GAME_TEXT_CTITLED_WIN_H

#include "game/types.h"

/* Table of virtual functions: CTitledWin_vtable. */
typedef struct CTitledWin {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0x14 - 0x4];
    s32 unknown_14;                     /* 0x14 */
    s32 unknown_18;                     /* 0x18 */
    s32 unknown_1C;                     /* 0x1C */
    s32 unknown_20;                     /* 0x20 */
    s32 unknown_24;                     /* 0x24 */
    s32 unknown_28;                     /* 0x28 */
    void *unknown_2C;                   /* 0x2C */
} CTitledWin;

#endif
