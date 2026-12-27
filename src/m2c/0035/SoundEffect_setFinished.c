#include "common.h"
#include "m2c_macros.h"

/* Marks the sound as over, so that the manager deletes it in the same step. */
void SoundEffect_setFinished(void ****arg0) {
    M2C_FIELD(arg0, s8 *, 0x70) = 1;
}
