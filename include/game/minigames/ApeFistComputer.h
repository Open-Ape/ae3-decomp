#ifndef GAME_MINIGAMES_APE_FIST_COMPUTER_H
#define GAME_MINIGAMES_APE_FIST_COMPUTER_H

#include "game/types.h"

/* 0x2D70 bytes. Table of virtual functions: ApeFistComputer_vtable. */
typedef struct ApeFistComputer {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0x2A8 - 0x4];
    s32 unknown_2A8;                    /* 0x2A8 */
    s32 unknown_2AC;                    /* 0x2AC */
    u8 pad2B0[0x2D30 - 0x2B0];
    s8 unknown_2D30;                    /* 0x2D30 */
    u8 pad2D31[0x2D54 - 0x2D31];
    void *unknown_2D54;                 /* 0x2D54 */
    u8 pad2D58[0x2D6C - 0x2D58];
    s32 unknown_2D6C;                   /* 0x2D6C */
} ApeFistComputer;

#endif
