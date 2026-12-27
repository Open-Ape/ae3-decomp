#ifndef GAME_TABLES_WARP_GATE_SCREEN_H
#define GAME_TABLES_WARP_GATE_SCREEN_H

#include "game/types.h"

struct Scene;

/* 0x60 bytes. Table of virtual functions: WarpGateScreen_vtable. */
typedef struct WarpGateScreen {
    const void *vtable;                 /* 0x00 */
    u8 unknown_4;                       /* 0x04 */
    b8 enabled;                         /* 0x05 */
    u8 pad06[0x8 - 0x6];
    struct Scene *scene;                /* 0x08 */
    void *unknown_C;                    /* 0x0C */
    b8 unknown_10;                      /* 0x10 */
    u8 pad11[0x20 - 0x11];
    SimdVector unknown_20;              /* 0x20 */
    SimdVector unknown_30;              /* 0x30 */
    b8 active;                          /* 0x40 */
    u8 pad41[0x44 - 0x41];
    s32 key;                            /* 0x44 */
    s32 current;                        /* 0x48 */
    s32 pending;                        /* 0x4C */
    s32 previous;                       /* 0x50 */
    s32 status;                         /* 0x54 */
    u8 pad58[0x60 - 0x58];
} WarpGateScreen;

#endif
