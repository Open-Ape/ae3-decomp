#include "common.h"
#include "m2c_macros.h"
#include "game/sound/SoundMonitor_BgmTask.h"

M2C_UNK bgm_unload(s32);
s32 SHandle_isAlive(s32);

/* Removes the song that belongs to the debug task for music, if there is one, when the task ends. */
void SoundMonitor_BgmTask_end(SoundMonitor_BgmTask *self) {
    if (!(SHandle_isAlive(self->unknown_20) & 0xFF)) {
        return;
    }
    bgm_unload(self->unknown_20);
}
