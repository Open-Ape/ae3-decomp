#ifndef GAME_MENUS_BOOK_SHOP_H
#define GAME_MENUS_BOOK_SHOP_H

#include "game/types.h"

struct Dialog;

/* 0x210 bytes. Table of virtual functions: BookShop_vtable. */
typedef struct BookShop {
    const void *vtable;                 /* 0x00 */
    s32 state;                          /* 0x04 */
    s32 unknown_8;                      /* 0x08 */
    u8 page[8];                         /* 0x0C */
    u8 pad14[0x18 - 0x14];
    void *page_rows;                    /* 0x18 */
    u8 page_rest[8];                    /* 0x1C */
    s32 wallet;                         /* 0x24: also anim */
    u8 pad28[0x34 - 0x28];
    u8 wait[4];                         /* 0x34 */
    struct Dialog *dialog;              /* 0x38 */
    u32 unknown_3C;                     /* 0x3C */
    SimdVector position;                /* 0x40 */
    SimdVector step;                    /* 0x50 */
    SimdOctaword move;                  /* 0x60 */
    SimdOctaword confirm;               /* 0x80 */
    SimdOctaword back;                  /* 0xA0 */
    SimdOctaword keyC0;                 /* 0xC0: also sound */
    SimdOctaword keyE0;                 /* 0xE0 */
    SimdOctaword error;                 /* 0x100 */
    SimdOctaword image;                 /* 0x120: also style */
    SimdOctaword extra;                 /* 0x140 */
    SimdOctaword overlay;               /* 0x160 */
    void *unknown_180;                  /* 0x180 */
    u8 pad184[0x190 - 0x184];
    SimdVector unknown_190;             /* 0x190 */
    SimdVector unknown_1A0;             /* 0x1A0 */
    SimdVector unknown_1B0;             /* 0x1B0 */
    SimdVector unknown_1C0;             /* 0x1C0 */
    s32 selection;                      /* 0x1D0: also selected */
    u8 done;                            /* 0x1D4 */
    u8 pad1D5[0x1D8 - 0x1D5];
    s32 delay;                          /* 0x1D8 */
    s32 phase;                          /* 0x1DC */
    SimdOctaword name;                  /* 0x1E0 */
    s32 first;                          /* 0x200: also label */
    s32 separator;                      /* 0x204: also second */
    s32 number;                         /* 0x208: also third */
    s32 fourth;                         /* 0x20C */
} BookShop;

#endif
