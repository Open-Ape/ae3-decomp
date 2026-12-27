#ifndef GAME_ENEMIES_TRIGGER_H
#define GAME_ENEMIES_TRIGGER_H

#include "game/types.h"

/* Table of virtual functions: Trigger_vtable. */
typedef struct Trigger {
    const void *vtable;                 /* 0x00 */
    char *unknown_4;                    /* 0x04 */
    s32 unknown_8;                      /* 0x08 */
    s32 unknown_C;                      /* 0x0C */
    s32 unknown_10;                     /* 0x10 */
    s32 unknown_14;                     /* 0x14 */
    u8 pad18[0x1C - 0x18];
    s32 unknown_1C;                     /* 0x1C */
    u8 pad20[0x44 - 0x20];
    s32 unknown_44;                     /* 0x44 */
    s32 unknown_48;                     /* 0x48 */
    u8 pad4C[0x78 - 0x4C];
    s32 unknown_78;                     /* 0x78 */
    u8 pad7C[0xB0 - 0x7C];
    s32 unknown_B0;                     /* 0xB0 */
    s32 unknown_B4;                     /* 0xB4 */
    s32 unknown_B8;                     /* 0xB8 */
    s32 unknown_BC;                     /* 0xBC */
    s32 unknown_C0;                     /* 0xC0 */
    s32 unknown_C4;                     /* 0xC4 */
    s32 unknown_C8;                     /* 0xC8 */
    s32 unknown_CC;                     /* 0xCC */
    s32 unknown_D0;                     /* 0xD0 */
    s32 unknown_D4;                     /* 0xD4 */
    s32 unknown_D8;                     /* 0xD8 */
    s32 unknown_DC;                     /* 0xDC */
    s32 unknown_E0;                     /* 0xE0 */
    s32 unknown_E4;                     /* 0xE4 */
    s32 unknown_E8;                     /* 0xE8 */
    s32 unknown_EC;                     /* 0xEC */
    s32 unknown_F0;                     /* 0xF0 */
    s32 unknown_F4;                     /* 0xF4 */
    s32 unknown_F8;                     /* 0xF8 */
    s32 unknown_FC;                     /* 0xFC */
    s32 unknown_100;                    /* 0x100 */
    s32 unknown_104;                    /* 0x104 */
    s32 unknown_108;                    /* 0x108 */
    s32 unknown_10C;                    /* 0x10C */
} Trigger;

#endif
