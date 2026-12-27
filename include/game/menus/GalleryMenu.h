#ifndef GAME_MENUS_GALLERY_MENU_H
#define GAME_MENUS_GALLERY_MENU_H

#include "game/types.h"

/* Table of virtual functions: GalleryMenu_vtable.A derived class
 * begins with GalleryMenu_FIELDS. */
#define GalleryMenu_FIELDS \
    const void *vtable;                 /* 0x00 */ \
    void *rows;                         /* 0x04 */ \
    s32 count;                          /* 0x08 */ \
    u8 pad0C[0x8C - 0xC]; \
    s32 unknown_8C;                     /* 0x8C */ \
    SimdOctaword key;                   /* 0x90 */ \
    s32 first;                          /* 0xB0 */ \
    s32 unknown_B4;                     /* 0xB4 */ \
    u8 padB8[0x100 - 0xB8]; \
    u8 flags[1];                        /* 0x100 */ \
    u8 pad101[0x110 - 0x101]; \
    u8 done;                            /* 0x110 */ \
    s8 unknown_111;                     /* 0x111 */ \
    s8 unknown_112;                     /* 0x112 */ \
    u8 pad113[0x114 - 0x113]; \
    s32 unknown_114;                    /* 0x114 */ \
    s32 unknown_118;                    /* 0x118 */ \
    u8 pad11C[0x120 - 0x11C]; \
    SimdVector unknown_120;             /* 0x120 */ \
    SimdVector unknown_130;             /* 0x130 */ \
    s32 limit;                          /* 0x140 */ \
    s32 unknown_144;                    /* 0x144 */ \
    u8 pad148[0x1B0 - 0x148]; \
    char control[16];                   /* 0x1B0 */

typedef struct GalleryMenu {
    GalleryMenu_FIELDS
} GalleryMenu;

#endif
