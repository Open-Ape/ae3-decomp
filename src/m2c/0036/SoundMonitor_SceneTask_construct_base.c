#include "common.h"
#include "m2c_macros.h"
#include "game/sound/SoundMonitor_SceneTask.h"

M2C_UNK CTask_construct_base(void *, s32);
M2C_UNK State_set(s32, M2C_UNK);
M2C_UNK StateStack_construct(void *);
s32 StateStack_current(void *);
s32 SHandle_none();
extern M2C_UNK SoundMonitor_SceneTask_vtable;

/* Makes a debug task that can start a scene; copy for derived classes, not used. */
void SoundMonitor_SceneTask_construct_base(SoundMonitor_SceneTask *self) {
    void *temp_s1;

    temp_s1 = &self->unknown_18;
    CTask_construct_base(self, SHandle_none());
    self->vtable = &SoundMonitor_SceneTask_vtable;
    StateStack_construct(temp_s1);
    M2C_FIELD(self, s32 *, 0x14) = 0;
    State_set(StateStack_current(temp_s1), 3);
    self->unknown_1C = 0;
}
