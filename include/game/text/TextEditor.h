#ifndef GAME_TEXT_TEXT_EDITOR_H
#define GAME_TEXT_TEXT_EDITOR_H

#include "game/types.h"

/* 0x760 bytes. Table of virtual functions: TextEditor_vtable. */
typedef struct TextEditor {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0x238 - 0x4];
    s32 unknown_238;                    /* 0x238 */
    s32 unknown_23C;                    /* 0x23C */
    f32 unknown_240;                    /* 0x240 */
    u8 pad244[0x250 - 0x244];
    SimdVector unknown_250;             /* 0x250 */
    f32 unknown_260;                    /* 0x260 */
    u8 pad264[0x26C - 0x264];
    s32 ids[2];                         /* 0x26C */
    char unknown_274[20];               /* 0x274 */
    void *parts[5];                     /* 0x288 */
    void *last;                         /* 0x29C */
    char space[224];                    /* 0x2A0 */
    char state[816];                    /* 0x380 */
    void *handles[2];                   /* 0x6B0 */
    u8 pad6B8[0x6C0 - 0x6B8];
    char group[1];                      /* 0x6C0 */
    u8 pad6C1[0x75C - 0x6C1];
    s32 unknown_75C;                    /* 0x75C */
} TextEditor;

#endif
