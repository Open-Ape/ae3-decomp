#ifndef GAME_MENUS_MONKEY_BOOK_H
#define GAME_MENUS_MONKEY_BOOK_H

#include "game/types.h"

/* 0x4D0 bytes. Table of virtual functions: MonkeyBook_vtable. */
typedef struct MonkeyBook {
    const void *vtable;                 /* 0x00 */
    u8 current;                         /* 0x04 */
    u8 active;                          /* 0x05: also next, on */
    u8 pad06[0x8 - 0x6];
    s32 unknown_8;                      /* 0x08 */
    u8 unknown_C;                       /* 0x0C */
    u8 pad0D[0x10 - 0xD];
    s32 unknown_10;                     /* 0x10 */
    f32 unknown_14;                     /* 0x14 */
    u32 state;                          /* 0x18 */
    void *unknown_1C;                   /* 0x1C */
    u8 pad20[0x44 - 0x20];
    u8 unknown_44;                      /* 0x44 */
    u8 pad45[0x48 - 0x45];
    s32 unknown_48;                     /* 0x48 */
    s32 unknown_4C;                     /* 0x4C */
    void *vt50;                         /* 0x50 */
    void *unknown_54;                   /* 0x54 */
    s32 unknown_58;                     /* 0x58 */
    s32 unknown_5C;                     /* 0x5C */
    s32 unknown_60;                     /* 0x60 */
    s32 unknown_64;                     /* 0x64 */
    u8 unknown_68;                      /* 0x68 */
    u8 pad69[0x6C - 0x69];
    s32 unknown_6C;                     /* 0x6C */
    s32 unknown_70;                     /* 0x70 */
    u8 pad74[0x78 - 0x74];
    s32 unknown_78;                     /* 0x78 */
    u8 pad7C[0x8C - 0x7C];
    u8 unknown_8C;                      /* 0x8C */
    u8 pad8D[0x90 - 0x8D];
    s32 unknown_90;                     /* 0x90 */
    u8 pad94[0xA0 - 0x94];
    f32 unknown_A0;                     /* 0xA0 */
    u8 padA4[0xC0 - 0xA4];
    s64 unknown_C0;                     /* 0xC0 */
    u8 padC8[0xD0 - 0xC8];
    void *unknown_D0;                   /* 0xD0 */
    u8 padD4[0xD8 - 0xD4];
    s32 unknown_D8;                     /* 0xD8 */
    u8 padDC[0xE8 - 0xDC];
    u8 unknown_E8;                      /* 0xE8 */
    u8 padE9[0x104 - 0xE9];
    s32 unknown_104;                    /* 0x104 */
    s32 unknown_108;                    /* 0x108 */
    u8 unknown_10C;                     /* 0x10C */
    u8 pad10D[0x110 - 0x10D];
    s32 unknown_110;                    /* 0x110 */
    s32 unknown_114;                    /* 0x114 */
    s32 unknown_118;                    /* 0x118 */
    s32 unknown_11C;                    /* 0x11C */
    s8 unknown_120;                     /* 0x120 */
    u8 unknown_121;                     /* 0x121 */
    u8 unknown_122;                     /* 0x122 */
    u8 pad123[0x124 - 0x123];
    s32 unknown_124;                    /* 0x124 */
    s32 unknown_128;                    /* 0x128 */
    s32 unknown_12C;                    /* 0x12C */
    f32 unknown_130;                    /* 0x130 */
    f32 unknown_134;                    /* 0x134 */
    s32 unknown_138;                    /* 0x138 */
    f32 unknown_13C;                    /* 0x13C */
    u8 pad140[0x160 - 0x140];
    s32 unknown_160;                    /* 0x160 */
    u8 pad164[0x190 - 0x164];
    s64 unknown_190;                    /* 0x190 */
    u8 pad198[0x1A0 - 0x198];
    s32 unknown_1A0;                    /* 0x1A0 */
    s32 unknown_1A4;                    /* 0x1A4 */
    s32 unknown_1A8;                    /* 0x1A8 */
    s32 unknown_1AC;                    /* 0x1AC */
    s32 unknown_1B0;                    /* 0x1B0 */
    s32 unknown_1B4;                    /* 0x1B4 */
    s32 unknown_1B8;                    /* 0x1B8 */
    s32 unknown_1BC;                    /* 0x1BC */
    s32 unknown_1C0;                    /* 0x1C0 */
    u8 pad1C4[0x200 - 0x1C4];
    s32 unknown_200;                    /* 0x200 */
    u8 pad204[0x240 - 0x204];
    s32 unknown_240;                    /* 0x240 */
    u8 pad244[0x280 - 0x244];
    u8 unknown_280;                     /* 0x280 */
    u8 pad281[0x284 - 0x281];
    s32 unknown_284;                    /* 0x284 */
    s32 unknown_288;                    /* 0x288 */
    u8 pad28C[0x2C4 - 0x28C];
    void *unknown_2C4;                  /* 0x2C4 */
    s32 unknown_2C8;                    /* 0x2C8 */
    s32 unknown_2CC;                    /* 0x2CC */
    s32 unknown_2D0;                    /* 0x2D0 */
    u8 pad2D4[0x2DC - 0x2D4];
    s8 unknown_2DC;                     /* 0x2DC */
    u8 unknown_2DD;                     /* 0x2DD */
    s8 unknown_2DE;                     /* 0x2DE */
    u8 unknown_2DF;                     /* 0x2DF */
    void *unknown_2E0;                  /* 0x2E0 */
    u8 pad2E4[0x2F0 - 0x2E4];
    u8 unknown_2F0;                     /* 0x2F0 */
    u8 pad2F1[0x2F4 - 0x2F1];
    s32 unknown_2F4;                    /* 0x2F4 */
    s32 unknown_2F8;                    /* 0x2F8 */
    s32 unknown_2FC;                    /* 0x2FC */
    s32 unknown_300;                    /* 0x300 */
    u8 pad304[0x310 - 0x304];
    SimdVector unknown_310;             /* 0x310 */
    SimdVector unknown_320;             /* 0x320 */
    s32 unknown_330;                    /* 0x330 */
    u8 pad334[0x390 - 0x334];
    u8 unknown_390;                     /* 0x390 */
    u8 pad391[0x394 - 0x391];
    s32 unknown_394;                    /* 0x394 */
    u8 pad398[0x3B8 - 0x398];
    s32 unknown_3B8;                    /* 0x3B8 */
    u8 pad3BC[0x418 - 0x3BC];
    s32 unknown_418;                    /* 0x418 */
    u8 pad41C[0x448 - 0x41C];
    s64 unknown_448;                    /* 0x448 */
    u8 pad450[0x478 - 0x450];
    s32 unknown_478;                    /* 0x478 */
    u8 pad47C[0x47D - 0x47C];
    b8 unknown_47D;                     /* 0x47D */
    u8 pad47E[0x4A8 - 0x47E];
    s64 unknown_4A8;                    /* 0x4A8 */
    u8 pad4B0[0x4B8 - 0x4B0];
    u8 unknown_4B8;                     /* 0x4B8 */
    u8 pad4B9[0x4BC - 0x4B9];
    s32 unknown_4BC;                    /* 0x4BC */
    s8 unknown_4C0;                     /* 0x4C0 */
    u8 pad4C1[0x4D0 - 0x4C1];
} MonkeyBook;

#endif
