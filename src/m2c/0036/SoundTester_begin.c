#include "common.h"
#include "game/sound/SoundTester.h"

/* Sets the first bank to 3 and the first effect to 7 when the task starts; nothing reads these numbers any more. */
void SoundTester_begin(SoundTester *self) {
    self->unknown_20 = 3;
    self->unknown_24 = 7;
}
