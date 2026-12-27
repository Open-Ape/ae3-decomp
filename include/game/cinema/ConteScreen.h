#ifndef GAME_CINEMA_CONTE_SCREEN_H
#define GAME_CINEMA_CONTE_SCREEN_H

#include "game/types.h"

/* Table of virtual functions: ConteScreen_vtable. */
typedef struct ConteScreen {
    const void *vtable;                 /* 0x00 */
    s8 unknown_4;                       /* 0x04 */
    b8 active;                          /* 0x05 */
    u8 pad06[0x8 - 0x6];
    s32 unknown_8;                      /* 0x08 */
    u8 pad0C[0x10 - 0xC];
    s64 unknown_10;                     /* 0x10 */
    b8 cleared;                         /* 0x18 */
    b8 failed;                          /* 0x19 */
    u8 pad1A[0x1C - 0x1A];
    s32 state;                          /* 0x1C */
    f32 timer;                          /* 0x20 */
    u8 pad24[0x4C - 0x24];
    u8 unknown_4C;                      /* 0x4C */
    u8 pad4D[0xA8 - 0x4D];
    s32 unknown_A8;                     /* 0xA8 */
    u8 padAC[0xAD - 0xAC];
    u8 unknown_AD;                      /* 0xAD */
    u8 padAE[0xB0 - 0xAE];
    f32 unknown_B0;                     /* 0xB0 */
    u8 padB4[0xB8 - 0xB4];
    f32 unknown_B8;                     /* 0xB8 */
    u8 padBC[0x108 - 0xBC];
    s32 unknown_108;                    /* 0x108 */
    u8 pad10C[0x16C - 0x10C];
    u8 unknown_16C;                     /* 0x16C */
    u8 pad16D[0x1B0 - 0x16D];
    SimdVector message;                 /* 0x1B0: also message_place */
    SimdVector message_size;            /* 0x1C0 */
    char message_styleName[32];         /* 0x1D0 */
    s32 message_handle;                 /* 0x1F0 */
    f32 message_opacity;                /* 0x1F4 */
    b8 message_stays;                   /* 0x1F8 */
    b8 message_instant;                 /* 0x1F9 */
    b8 message_fadesIn;                 /* 0x1FA */
    b8 message_visible;                 /* 0x1FB */
    b8 message_showsNextPage;           /* 0x1FC */
    b8 message_centred;                 /* 0x1FD */
    u8 pad1FE[0x240 - 0x1FE];
    s32 sound;                          /* 0x240 */
} ConteScreen;

#endif
