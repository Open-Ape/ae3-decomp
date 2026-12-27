#include "common.h"
#include "m2c_macros.h"
#include "game/sound/SoundMonitor_SceneTask.h"

void *startScene_create();
M2C_UNK State_step(s32);
s32 StateStack_current(void *);
extern s32 D_006496FC;

/* Counts frames and makes the first scene of the game (language, loading picture or memory card check) when the cross
 * button is pressed. */
void SoundMonitor_SceneTask_update(SoundMonitor_SceneTask *self) {
    M2C_FIELD(self, s32 *, 0x14) = (s32) (M2C_FIELD(self, s32 *, 0x14) + 1);
    State_step(StateStack_current(&self->unknown_18));
    if (D_006496FC & 0x80) {
        self->unknown_1C = startScene_create();
    }
}
