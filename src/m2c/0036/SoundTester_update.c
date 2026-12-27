#include "common.h"
#include "m2c_macros.h"
#include "game/sound/SoundTester.h"

M2C_UNK SoundStream_update();
M2C_UNK SoundTester_emptySecondStep();
M2C_UNK SoundTester_emptyFirstStep();
M2C_UNK SoundTester_testPositionedSound();
M2C_UNK SoundTester_drawSlotStatus();
M2C_UNK SoundTester_openSoundLog();
M2C_UNK SoundTester_emptyStepAfterStreams();
M2C_UNK SoundTester_testClearMusic();
M2C_UNK SoundTester_testPinkSong();
M2C_UNK SoundTester_testCursorSoundVolume();

/* Runs all sound tests once per frame, and the update of the sound streams as well; opens the log of sound effects in
 * the first frame. */
void SoundTester_update(SoundTester *self) {
    s32 temp_t7;

    temp_t7 = self->unknown_18 + 1;
    self->unknown_18 = temp_t7;
    if (temp_t7 == 1) {
        SoundTester_openSoundLog();
    }
    SoundTester_emptyFirstStep();
    SoundTester_emptySecondStep();
    SoundTester_testPositionedSound();
    SoundTester_drawSlotStatus();
    SoundStream_update();
    SoundTester_emptyStepAfterStreams();
    SoundTester_testClearMusic();
    SoundTester_testPinkSong();
    SoundTester_addTagHandler();
    SoundTester_testCursorSoundVolume();
}
