#ifndef GAME_MENUS_QUESTION_PANEL_H
#define GAME_MENUS_QUESTION_PANEL_H

#include "game/types.h"

/* 0x150 bytes. Table of virtual functions: QuestionPanel_vtable. */
typedef struct QuestionPanel {
    const void *vtable;                 /* 0x00 */
    u8 pad04[0xC - 0x4];
    s32 unknown_C;                      /* 0x0C */
    b8 done;                            /* 0x10 */
    u8 pad11[0x70 - 0x11];
    SimdVector unknown_70;              /* 0x70 */
    SimdVector unknown_80;              /* 0x80 */
    u8 pad90[0x134 - 0x90];
    s32 unknown_134;                    /* 0x134 */
    u32 unknown_138;                    /* 0x138 */
    s32 result;                         /* 0x13C */
    void *unknown_140;                  /* 0x140 */
    u8 pad144[0x150 - 0x144];
} QuestionPanel;

#endif
