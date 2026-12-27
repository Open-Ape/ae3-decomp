#ifndef GAME_SOUND_SOUND_MONITOR_SCENE_TASK_H
#define GAME_SOUND_SOUND_MONITOR_SCENE_TASK_H

#include "game/text/CTask.h"

/* Table of virtual functions: SoundMonitor_SceneTask_vtable, below CTask.*/
typedef struct SoundMonitor_SceneTask {
    CTask_FIELDS
    s32 unknown_1C;                     /* 0x1C */
} SoundMonitor_SceneTask;

#endif
