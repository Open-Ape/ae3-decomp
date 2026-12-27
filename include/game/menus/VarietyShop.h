#ifndef GAME_MENUS_VARIETY_SHOP_H
#define GAME_MENUS_VARIETY_SHOP_H

#include "game/types.h"

struct Counter;
struct Dialog;

/* 0x240 bytes. Table of virtual functions: VarietyShop_vtable. */
typedef struct VarietyShop {
    const void *vtable;                 /* 0x00 */
    s32 state;                          /* 0x04 */
    s32 unknown_8;                      /* 0x08 */
    u8 page[8];                         /* 0x0C */
    s32 items;                          /* 0x14 */
    struct Counter *counters;           /* 0x18: also page_rows */
    u8 page_rest[8];                    /* 0x1C */
    u8 pad24[0x28 - 0x24];
    s32 unknown_28;                     /* 0x28 */
    u8 pad2C[0x34 - 0x2C];
    u8 wait[4];                         /* 0x34 */
    struct Dialog *dialog;              /* 0x38 */
    u32 unknown_3C;                     /* 0x3C */
    SimdVector position;                /* 0x40 */
    SimdVector offset;                  /* 0x50: also step */
    SimdOctaword move;                  /* 0x60 */
    SimdOctaword confirm;               /* 0x80 */
    SimdOctaword back;                  /* 0xA0 */
    SimdOctaword keyC0;                 /* 0xC0: also sound */
    SimdOctaword keyE0;                 /* 0xE0 */
    SimdOctaword error;                 /* 0x100 */
    SimdOctaword image;                 /* 0x120: also style */
    u8 pad140[0x180 - 0x140];
    s32 unknown_180;                    /* 0x180 */
    u8 pad184[0x190 - 0x184];
    SimdVector unknown_190;             /* 0x190 */
    SimdVector unknown_1A0;             /* 0x1A0 */
    SimdVector unknown_1B0;             /* 0x1B0 */
    SimdVector unknown_1C0;             /* 0x1C0 */
    s32 selection;                      /* 0x1D0: also selected */
    u8 done;                            /* 0x1D4 */
    u8 pad1D5[0x1D8 - 0x1D5];
    s32 pending;                        /* 0x1D8: also phase */
    s32 first;                          /* 0x1DC: also label */
    s32 separator;                      /* 0x1E0: also second */
    s32 third;                          /* 0x1E4 */
    u8 pad1E8[0x1F0 - 0x1E8];
    s32 special;                        /* 0x1F0: also detail */
    s32 unknown_1F4;                    /* 0x1F4 */
    u8 pad1F8[0x200 - 0x1F8];
    SimdVector unknown_200;             /* 0x200 */
    SimdVector unknown_210;             /* 0x210 */
    s32 unknown_220;                    /* 0x220 */
    s32 unknown_224;                    /* 0x224 */
    u8 pad228[0x230 - 0x228];
    s32 delay;                          /* 0x230 */
    u8 pad234[0x240 - 0x234];
} VarietyShop;

#endif
