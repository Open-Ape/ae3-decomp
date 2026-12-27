#ifndef GAME_SOUND_SOUND_MONITOR_BGM_TASK_H
#define GAME_SOUND_SOUND_MONITOR_BGM_TASK_H

#include "game/text/CTask.h"

/* Table of virtual functions: SoundMonitor_BgmTask_vtable, below CTask.*/
typedef struct SoundMonitor_BgmTask {
    CTask_FIELDS
    char *unknown_1C;                   /* 0x1C */
    s32 unknown_20;                     /* 0x20 */
    void *unknown_24;                   /* 0x24 */
    s32 unknown_28;                     /* 0x28 */
} SoundMonitor_BgmTask;

#endif
