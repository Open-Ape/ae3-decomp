#include "common.h"
#include "m2c_macros.h"
#include "game/sound/SoundTester.h"

M2C_UNK CTask_construct_base(void *, s32);
s32 SHandle_none();
extern M2C_UNK SoundTester_vtable;

/* Makes the task with the sound tests when the task of the sound system starts. */
void SoundTester_construct(SoundTester *self) {
    CTask_construct_base(self, SHandle_none());
    self->unknown_18 = 0;
    M2C_FIELD(self, s32 *, 0x14) = 0;
    self->vtable = &SoundTester_vtable;
}
