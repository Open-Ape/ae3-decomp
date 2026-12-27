#ifndef GAME_MENUS_PHONE_H
#define GAME_MENUS_PHONE_H

#include "game/types.h"

/* 0xE0 bytes. Table of virtual functions: Phone_vtable. */
typedef struct Phone {
    const void *vtable;                 /* 0x00 */
    b8 flag4;                           /* 0x04 */
    b8 flag5;                           /* 0x05 */
    u8 pad06[0x8 - 0x6];
    void *path;                         /* 0x08 */
    s32 layer;                          /* 0x0C */
    s32 unknown_10;                     /* 0x10 */
    u8 pad14[0x20 - 0x14];
    SimdVector unknown_20[8];           /* 0x20 */
    s32 group;                          /* 0xA0 */
    s32 unknown_A4;                     /* 0xA4 */
    s32 unknown_A8;                     /* 0xA8 */
    void *windows;                      /* 0xAC: also clips, list, clips_header */
    s32 count;                          /* 0xB0: also clips_unk4, windows_count */
    s32 clips_unk8;                     /* 0xB4 */
    b8 loaded;                          /* 0xB8: also flagB8 */
    u8 padB9[0xBC - 0xB9];
    s32 camera;                         /* 0xBC */
    SimdVector state;                   /* 0xC0 */
    SimdVector unknown_D0;              /* 0xD0 */
} Phone;

#endif
