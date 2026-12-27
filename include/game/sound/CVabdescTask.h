#ifndef GAME_SOUND_CVABDESC_TASK_H
#define GAME_SOUND_CVABDESC_TASK_H

#include "game/text/CTask.h"

/* 0x30 bytes. Table of virtual functions: CVabdescTask_vtable, below CTask. */
typedef struct CVabdescTask {
    CTask_FIELDS
    char *unknown_1C;                   /* 0x1C */
    char *unknown_20;                   /* 0x20 */
    s32 unknown_24;                     /* 0x24 */
    s32 unknown_28;                     /* 0x28 */
    u8 unknown_2C;                      /* 0x2C */
    u8 pad2D[0x30 - 0x2D];
} CVabdescTask;

#endif
