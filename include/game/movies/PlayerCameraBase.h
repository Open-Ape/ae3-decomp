#ifndef GAME_MOVIES_PLAYER_CAMERA_BASE_H
#define GAME_MOVIES_PLAYER_CAMERA_BASE_H

#include "game/types.h"

struct Body;

/* Table of virtual functions: PlayerCameraBase_vtable.A derived class
 * begins with PlayerCameraBase_FIELDS. */
#define PlayerCameraBase_FIELDS \
    const void *vtable;                 /* 0x00 */ \
    u8 pad04[0x30 - 0x4]; \
    SimdVector unknown_30;              /* 0x30 */ \
    SimdVector unknown_40;              /* 0x40 */ \
    u8 pad50[0x60 - 0x50]; \
    SimdVector unknown_60;              /* 0x60 */ \
    SimdVector unknown_70;              /* 0x70 */ \
    f32 unknown_80;                     /* 0x80 */ \
    f32 unknown_84;                     /* 0x84 */ \
    u8 pad88[0x8C - 0x88]; \
    void *target;                       /* 0x8C */ \
    u8 pad90[0x94 - 0x90]; \
    struct Body *body;                  /* 0x94 */ \
    u8 pad98[0xA0 - 0x98]; \
    s32 unknown_A0;                     /* 0xA0 */ \
    s32 unknown_A4;                     /* 0xA4 */ \
    s32 unknown_A8;                     /* 0xA8 */ \
    u8 padAC[0xB0 - 0xAC]; \
    SimdVector origin;                  /* 0xB0 */ \
    SimdVector unknown_C0;              /* 0xC0 */ \
    SimdVector unknown_D0;              /* 0xD0 */ \
    s32 unknown_E0;                     /* 0xE0 */ \
    s32 unknown_E4;                     /* 0xE4 */ \
    s32 unknown_E8;                     /* 0xE8 */ \
    f32 originY;                        /* 0xEC */ \
    s32 unknown_F0;                     /* 0xF0 */ \
    s32 unknown_F4;                     /* 0xF4 */ \
    u8 padF8[0x100 - 0xF8]; \
    s32 unknown_100;                    /* 0x100 */ \
    s32 unknown_104;                    /* 0x104 */ \
    s32 unknown_108;                    /* 0x108 */ \
    u8 pad10C[0x110 - 0x10C]; \
    SimdVector unknown_110;             /* 0x110 */ \
    SimdVector unknown_120;             /* 0x120 */ \
    SimdVector unknown_130;             /* 0x130 */ \
    s32 unknown_140;                    /* 0x140 */ \
    s32 unknown_144;                    /* 0x144 */ \
    s32 unknown_148;                    /* 0x148 */ \
    s32 unknown_14C;                    /* 0x14C */ \
    s32 unknown_150;                    /* 0x150 */ \
    s32 unknown_154;                    /* 0x154 */ \
    u8 pad158[0x160 - 0x158]; \
    s32 unknown_160;                    /* 0x160 */ \
    s32 unknown_164;                    /* 0x164 */ \
    s32 unknown_168;                    /* 0x168 */ \
    u8 pad16C[0x170 - 0x16C]; \
    SimdVector unknown_170;             /* 0x170 */ \
    SimdVector unknown_180;             /* 0x180 */ \
    SimdVector unknown_190;             /* 0x190 */ \
    s32 unknown_1A0;                    /* 0x1A0 */ \
    s32 unknown_1A4;                    /* 0x1A4 */ \
    s32 unknown_1A8;                    /* 0x1A8 */ \
    s32 unknown_1AC;                    /* 0x1AC */ \
    s32 unknown_1B0;                    /* 0x1B0 */ \
    s32 unknown_1B4;                    /* 0x1B4 */ \
    u8 pad1B8[0x1C0 - 0x1B8]; \
    s32 unknown_1C0;                    /* 0x1C0 */ \
    s32 unknown_1C4;                    /* 0x1C4 */ \
    s32 unknown_1C8;                    /* 0x1C8 */ \
    u8 pad1CC[0x1D0 - 0x1CC]; \
    SimdVector unknown_1D0;             /* 0x1D0 */ \
    SimdVector unknown_1E0;             /* 0x1E0 */ \
    SimdVector unknown_1F0;             /* 0x1F0 */ \
    s32 unknown_200;                    /* 0x200 */ \
    s32 unknown_204;                    /* 0x204 */ \
    s32 unknown_208;                    /* 0x208 */ \
    s32 unknown_20C;                    /* 0x20C */ \
    s32 unknown_210;                    /* 0x210 */ \
    s32 unknown_214;                    /* 0x214 */ \
    u8 pad218[0x220 - 0x218]; \
    s32 unknown_220;                    /* 0x220 */ \
    s32 unknown_224;                    /* 0x224 */ \
    s32 unknown_228;                    /* 0x228 */ \
    s32 unknown_22C;                    /* 0x22C */ \
    f32 unknown_230;                    /* 0x230 */ \
    s32 unknown_234;                    /* 0x234 */ \
    s32 unknown_238;                    /* 0x238 */ \
    u8 pad23C[0x24C - 0x23C]; \
    f32 unknown_24C;                    /* 0x24C */ \
    u8 pad250[0x268 - 0x250]; \
    f32 unknown_268;                    /* 0x268 */ \
    u8 pad26C[0x274 - 0x26C]; \
    s32 unknown_274;                    /* 0x274 */ \
    s32 unknown_278;                    /* 0x278 */ \
    s32 unknown_27C;                    /* 0x27C */ \
    s32 unknown_280;                    /* 0x280 */ \
    s32 unknown_284;                    /* 0x284 */ \
    s32 unknown_288;                    /* 0x288 */ \
    s32 unknown_28C;                    /* 0x28C */ \
    s32 unknown_290;                    /* 0x290 */ \
    s32 unknown_294;                    /* 0x294 */ \
    f32 unknown_298;                    /* 0x298 */ \
    s32 unknown_29C;                    /* 0x29C */ \
    s32 unknown_2A0;                    /* 0x2A0 */ \
    u8 pad2A4[0x380 - 0x2A4]; \
    u8 unknown_380;                     /* 0x380 */ \
    u8 pad381[0x3A0 - 0x381]; \
    f32 unknown_3A0;                    /* 0x3A0 */ \
    u8 pad3A4[0x3B0 - 0x3A4]; \
    SimdVector lastPosition;            /* 0x3B0 */ \
    SimdVector lastFacing;              /* 0x3C0 */ \
    SimdVector direction;               /* 0x3D0 */ \
    SimdVector step;                    /* 0x3E0 */ \
    f32 forward;                        /* 0x3F0 */ \
    f32 side;                           /* 0x3F4 */ \
    f32 screenX;                        /* 0x3F8 */ \
    f32 screenY;                        /* 0x3FC */ \
    f32 moving;                         /* 0x400 */ \
    f32 resting;                        /* 0x404 */ \
    s32 unknown_408;                    /* 0x408 */ \
    s32 unknown_40C;                    /* 0x40C */ \
    SimdVector anchor;                  /* 0x410 */ \
    b8 anchored;                        /* 0x420 */ \
    b8 unknown_421;                     /* 0x421 */

typedef struct PlayerCameraBase {
    PlayerCameraBase_FIELDS
} PlayerCameraBase;

#endif
