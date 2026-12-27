#include "common.h"
#include "m2c_macros.h"

M2C_UNK sound_stopAllVoices();
extern s32 D_0069802C;

/* Stops all sound effects at once and lets those that have been started so far count as ended, for example at the end
 * of an area or by the script order stopAll. */
void sound_stopAll(void) {
    sound_stopAllVoices();
    D_0069802C += 1;
}
